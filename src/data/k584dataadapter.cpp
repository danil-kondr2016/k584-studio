/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */
/**
 * \file k584dataadapter.cpp
 */

#include "k584dataadapter.h"

#include "invalidformaterror.h"
#include "toobigfileerror.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <random>
#include <sstream>

#include <cbor.h>

/// Тег \p k584head: заголовок файла К584.
constexpr uint64_t TAG_K584_HEAD = 0x6B35383468656164ULL;
/// Тег \p k584dec: дескрипторы декодирования кода.
constexpr uint64_t TAG_K584_DEC = 0x6B35383464656320ULL;
/// Тег \p k584code: микрокод.
constexpr uint64_t TAG_K584_CODE = 0x6B353834636F6465ULL;
/// Тег 0xD9F7 (55799): объект CBOR.
constexpr uint64_t TAG_CBOR = 55799ULL;
/// Тег 71: массив чисел в формате uint64le.
constexpr uint64_t TAG_UINT64LE_ARRAY = 71ULL;

/**
 * Преобразовать массив из 8 байт в 64-битное целое беззнаковое число.
 *
 * \todo оптимизировать преобразование чисел из формата little-endian
 *
 * \param arr массив байт, описывающих число в формате little-endian
 * \result целое беззнаковое 64-битное число
 */
static inline uint64_t array_to_uint64(const std::array<uint8_t, 8> &arr)
{
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    return *reinterpret_cast<const uint64_t *>(arr.data());
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    return __builtin_bswap64(*reinterpret_cast<const uint64_t *>(arr.data()));
#else
    return arr[0] | (arr[1] << 8) | (arr[2] << 16) | (arr[3] << 24)
        | ((uint64_t)arr[4] << 32)
        | ((uint64_t)arr[5] << 40)
        | ((uint64_t)arr[6] << 48)
        | ((uint64_t)arr[7] << 56);
#endif
}

/**
 * Преобразовать 64-битное целое беззнаковое число в массив.
 *
 * \todo оптимизировать преобразование чисел в формат little-endian
 *
 * \param x число, которое необходимо преобразовать
 * \result массив из 8 байт, описывающих число в формате little-endian
 */
static inline std::array<uint8_t, 8> uint64_to_array(uint64_t x)
{
    std::array<uint8_t, 8> result;
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    std::memcpy(result.data(), reinterpret_cast<char *>(&x), sizeof(x));
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    x = __builtin_bswap64(x);
    std::memcpy(result.data(), reinterpret_cast<char *>(&x), sizeof(x));
#else
    result[0] = (x & 0xFF);
    result[1] = ((x>>8) & 0xFF);
    result[2] = ((x>>16) & 0xFF);
    result[3] = ((x>>24) & 0xFF);
    result[4] = ((x>>32) & 0xFF);
    result[5] = ((x>>40) & 0xFF);
    result[6] = ((x>>48) & 0xFF);
    result[7] = ((x>>56) & 0xFF);
#endif
    return result;
}

K584DataAdapter::K584DataAdapter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder)
    : m_ROM(rom)
    , m_Decoder(decoder)
{}

/**
 * Получить строку из элемента CBOR.
 *
 * \param item элемент CBOR
 * \result строка в формате UTF-8
 */
static std::string get_string_from_item(cbor_item_t *item)
{
    std::ostringstream stringData;

    if (cbor_string_is_indefinite(item)) {
        size_t chunksCount = cbor_string_chunk_count(item);
        cbor_item_t **chunks = cbor_string_chunks_handle(item);

        for (size_t i = 0; i < chunksCount; i++) {
            size_t handleSize = cbor_bytestring_length(chunks[i]);
            auto handle = cbor_bytestring_handle(chunks[i]);
            stringData.write(reinterpret_cast<const char *>(handle), handleSize);
        }
    }
    else {
        size_t handleSize = cbor_bytestring_length(item);
        auto handle = cbor_bytestring_handle(item);
        stringData.write(reinterpret_cast<const char *>(handle), handleSize);
    }

    return stringData.str();
}

void K584DataAdapter::loadAllSections(cbor_item_t *item)
{
    try {
        if (!cbor_isa_array(item))
            throw InvalidFormatError("tagged item is not an array");

        size_t arraySize = cbor_array_size(item);
        if (arraySize < 3)
            throw InvalidFormatError("not enough elements inside the array");

        int mandatoryRead = 0;
        bool valid = true;

        for (size_t i = 0; i < arraySize; i++) {
            cbor_item_t *element = cbor_array_get(item, i);

            switch (mandatoryRead) {
            case 0:
                if (cbor_isa_tag(element) && cbor_tag_value(element) == uint64_t(TAG_K584_HEAD)) {
                    loadHeader(cbor_tag_item(element));
                    mandatoryRead = 1;
                }
                else {
                    valid = false;
                }
                break;
            case 1:
                if (cbor_isa_tag(element) && cbor_tag_value(element) == uint64_t(TAG_K584_DEC)) {
                    loadPackingDescriptors(cbor_tag_item(element));
                    mandatoryRead = 2;
                }
                break;
            case 2:
                if (cbor_isa_tag(element) && cbor_tag_value(element) == uint64_t(TAG_K584_CODE)) {
                    loadCodeSection(cbor_tag_item(element));
                    mandatoryRead = 3;
                }
                break;
            default:
                break;
            }
            cbor_decref(&element);

            if (!valid)
                break;
        }

        if (!valid || mandatoryRead < 3)
            throw InvalidFormatError("invalid format");
    }
    catch (...) {
        if (item)
            cbor_decref(&item);
        throw;
    }

    if (item)
        cbor_decref(&item);
}

void K584DataAdapter::loadHeader(cbor_item_t *item)
{
    try {
        if (!cbor_isa_map(item))
            throw InvalidFormatError("header is not map");

        bool valid = false;

        size_t mapSize = cbor_map_size(item);
        auto mapElements = cbor_map_handle(item);

        for (size_t i = 0; i < mapSize; i++) {
            auto pair = mapElements[i];
            auto key = pair.key;

            if (cbor_isa_string(key)) {
                std::string key_str = get_string_from_item(key);
                if (key_str == "version") {
                    auto value = pair.value;
                    if (cbor_isa_uint(value)) {
                        m_version = cbor_get_int(value);
                        valid = true;
                    }
                }
            }
        }

        if (!valid)
            throw InvalidFormatError("invalid format");
    }
    catch (...) {
        if (item)
            cbor_decref(&item);
        throw;
    }

    if (item)
        cbor_decref(&item);
}

void K584DataAdapter::loadPackingDescriptors(cbor_item_t *item)
{
    m_packingDescriptors.clear();

    try {
        if (!cbor_isa_map(item))
            throw InvalidFormatError("packing descriptor list is not a map");

        bool valid = true;

        size_t mapSize = cbor_map_size(item);
        auto mapElements = cbor_map_handle(item);

        for (size_t i = 0; i < mapSize; i++) {
            struct cbor_pair pair = mapElements[i];
            cbor_item_t *key = pair.key;
            cbor_item_t *value = pair.value;

            ObjID object;
            CodeWord mask;
            int shift;

            if (cbor_isa_uint(key)) {
                uint64_t number = cbor_get_int(key);
                if (number >= std::numeric_limits<std::underlying_type<ObjID>::type>::max()) {
                    valid = false;
                    break;
                }

                object = ObjID(number);
            }
            else {
                valid = false;
                break;
            }

            if (cbor_isa_array(value) && cbor_array_size(value) == 2) {
                cbor_item_t **mask_shift = cbor_array_handle(value);

                if (cbor_isa_uint(mask_shift[0])) {
                    mask = cbor_get_int(mask_shift[0]);
                }
                else {
                    valid = false;
                    break;
                }

                if (cbor_isa_uint(mask_shift[1])) {
                    shift = cbor_get_int(mask_shift[1]);
                }
                else {
                    valid = false;
                    break;
                }

                m_packingDescriptors[object].mask = mask;
                m_packingDescriptors[object].shift = shift;
            }
        }

        if (!valid)
            throw InvalidFormatError("invalid format");
    }
    catch (...) {
        m_packingDescriptors.clear();
        if (item)
            cbor_decref(&item);
        throw;
    }

    if (item)
        cbor_decref(&item);
}

void K584DataAdapter::loadMicrocode(cbor_item_t *item)
{
    cbor_item_t *item1 = cbor_incref(item);

    try {
        if (cbor_isa_tag(item)) {
            if (cbor_tag_value(item) == uint64_t(TAG_UINT64LE_ARRAY)) {
                cbor_decref(&item1);
                item1 = cbor_tag_item(item);
            }
        }

        if (!cbor_isa_bytestring(item1)) {
            throw InvalidFormatError("invalid format");
        }

        std::stringstream code;
        if (cbor_bytestring_is_indefinite(item1)) {
            size_t chunksCount = cbor_bytestring_chunk_count(item1);
            cbor_item_t **chunks = cbor_bytestring_chunks_handle(item1);

            for (size_t i = 0; i < chunksCount; i++) {
                size_t handleSize = cbor_bytestring_length(chunks[i]);
                auto handle = cbor_bytestring_handle(chunks[i]);
                code.write(reinterpret_cast<const char *>(handle), handleSize);
            }
        }
        else {
            size_t handleSize = cbor_bytestring_length(item1);
            auto handle = cbor_bytestring_handle(item1);
            code.write(reinterpret_cast<const char *>(handle), handleSize);
        }

        code.seekg(0, code.beg);
        int address = 0;

        do {
            CodeWord instruction, codeWord;
            std::map<ObjID, CodeWord> unpacked;
            std::array<uint8_t, 8> int_buffer;

            code.read(reinterpret_cast<char *>(int_buffer.data()), int_buffer.size());
            if (code.eof())
                break;
            instruction = array_to_uint64(int_buffer);
            for (auto iter = m_packingDescriptors.cbegin(); iter != m_packingDescriptors.cend(); iter++) {
                ObjID objectId = iter->first;
                PackingDescriptor descriptor = iter->second;
                unpacked[objectId] = (instruction >> descriptor.shift) & descriptor.mask;
            }

            codeWord = m_Decoder->value(unpacked);
            m_ROM->setMicrocodeWord(address, codeWord);
            address++;
        }
        while (!code.eof() && address < N_INSTRUCTIONS);
    }
    catch (...) {
        if (item1)
            cbor_decref(&item1);

        throw;
    }

    if (item1)
        cbor_decref(&item1);
}

void K584DataAdapter::loadComments(cbor_item_t *item)
{
    if (!cbor_isa_map(item))
        throw InvalidFormatError("comments item is not a map");

    bool valid = true;

    size_t mapSize = cbor_map_size(item);
    auto mapElements = cbor_map_handle(item);

    for (size_t i = 0; i < mapSize; i++) {
        auto pair = mapElements[i];
        auto key = pair.key;
        auto value = pair.value;

        int address;
        if (cbor_isa_uint(key)) {
            auto value = cbor_get_int(key);
            if (value >= N_INSTRUCTIONS) {
                valid = false;
                break;
            }
            else {
                address = value;
            }
        }
        else {
            valid = false;
            break;
        }

        if (cbor_isa_string(value)) {
            std::string comment = get_string_from_item(value);
            m_ROM->setComment(address, comment);
        }
        else {
            valid = false;
            break;
        }
    }

    if (!valid)
        throw InvalidFormatError("invalid format");
}

void K584DataAdapter::loadBreakpoints(cbor_item_t *item)
{
    if (!cbor_isa_array(item))
        throw InvalidFormatError("invalid format");

    size_t arraySize = cbor_array_size(item);
    cbor_item_t **arrayItems = cbor_array_handle(item);

    for (size_t i = 0; i < arraySize; i++) {
        if (!cbor_isa_uint(arrayItems[i]))
            throw InvalidFormatError("invalid format");

        uint64_t address = cbor_get_int(arrayItems[i]);
        if (address >= N_INSTRUCTIONS)
            throw InvalidFormatError("invalid format");

        m_ROM->setBreakpoint(address);
    }
}

void K584DataAdapter::loadCodeSection(cbor_item_t *item)
{
    try {
        if (!cbor_isa_map(item))
            throw InvalidFormatError("invalid format");

        size_t mapSize = cbor_map_size(item);
        auto mapElements = cbor_map_handle(item);

        for (size_t i = 0; i < mapSize; i++) {
            auto pair = mapElements[i];
            auto key = pair.key;
            auto value = pair.value;

            if (cbor_isa_string(key)) {
                std::string key_str = get_string_from_item(key);
                if (key_str == "code") {
                    loadMicrocode(value);
                }
                else if (key_str == "comments") {
                    loadComments(value);
                }
                else if (key_str == "breakpoints") {
                    loadBreakpoints(value);
                }
            }
        }
    }
    catch (...) {
        if (item)
            cbor_decref(&item);
        throw;
    }

    if (item)
        cbor_decref(&item);
}

void K584DataAdapter::loadData(const std::filesystem::path &inputPath)
{
    if (!std::filesystem::is_regular_file(inputPath)) {
        throw InvalidFormatError("sequential file");
    }

    if (std::filesystem::file_size(inputPath) > 100LL*1024*1024) {
        throw TooBigFileError("Too big file: size of input is more than 100 MB");
    }

    cbor_item_t *cbor = nullptr;

    try {
        {
            std::ifstream input(inputPath, std::ios::binary);
            std::vector<char> data(std::filesystem::file_size(inputPath), 0);
            input.read(data.data(), data.size());

            struct cbor_load_result result;
            cbor = cbor_load(reinterpret_cast<cbor_data>(data.data()), data.size(), &result);
            if (result.error.code != CBOR_ERR_NONE)
                throw InvalidFormatError("failed to read CBOR file");
        }

        if (!cbor_isa_tag(cbor))
            throw InvalidFormatError("item is not a tag");
        if (cbor_tag_value(cbor) != 55799ULL)
            throw InvalidFormatError("item is not a self-described CBOR item");

        loadAllSections(cbor_tag_item(cbor));
        cbor_decref(&cbor);
    }
    catch (...) {
        if (cbor)
            cbor_decref(&cbor);
        throw;
    }

    if (cbor)
        cbor_decref(&cbor);
}

void K584DataAdapter::saveHeader(std::ostream &output)
{
    static const std::string version_str("version");
    uint8_t buf[128] = {0};
    size_t pos = 0, width = 128;

    pos += cbor_encode_tag(TAG_K584_HEAD, &buf[pos], width - pos);
    pos += cbor_encode_map_start(1, &buf[pos], width - pos);
    pos += cbor_encode_string_start(version_str.size(), &buf[pos], width - pos);
    memcpy(&buf[pos], version_str.data(), version_str.size());
    pos += version_str.size();
    pos += cbor_encode_uint(1, &buf[pos], width - pos);

    output.write(reinterpret_cast<const char *>(buf), pos);
}

void K584DataAdapter::savePackingDescriptors(std::ostream &output)
{
    uint8_t buf[32] = {0};
    std::ostringstream sdata;
    size_t width;

    width = cbor_encode_tag(TAG_K584_DEC, buf, 32);
    sdata.write(reinterpret_cast<const char *>(buf), width);

    int count = m_Decoder->fieldCount();
    width = cbor_encode_map_start(count, buf, 32);
    sdata.write(reinterpret_cast<const char *>(buf), width);

    for (int i = 0; i < count; i++) {
        ObjID objectId = m_Decoder->fieldIdAt(i);
        size_t pos = 0;

        pos += cbor_encode_uint(static_cast<std::underlying_type<ObjID>::type>(objectId), &buf[pos], 32 - pos);
        pos += cbor_encode_array_start(2, &buf[pos], 32 - pos);
        pos += cbor_encode_uint(m_Decoder->fieldMask(objectId), &buf[pos], 32 - pos);
        pos += cbor_encode_uint(m_Decoder->fieldShift(objectId), &buf[pos], 32 - pos);

        sdata.write(reinterpret_cast<const char *>(buf), pos);
    }

    std::string data = sdata.str();
    output.write(data.data(), data.size());
}

void K584DataAdapter::saveMicrocode(std::ostream &output)
{
    int code_size = 0;
    CodeWord default_code_word = m_Decoder->defaultValue();
    code_size = N_INSTRUCTIONS;
    for (; code_size > 0; code_size--)
        if (m_ROM->microcodeWord(code_size - 1) != default_code_word)
            break;

    static const std::string code_str("code");
    uint8_t buf[32] = {0};
    size_t width;

    width = cbor_encode_string_start(code_str.size(), buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);
    output.write(code_str.data(), code_str.size());

    width = cbor_encode_tag(TAG_UINT64LE_ARRAY, buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);

    std::string code;
    {
        std::ostringstream codeStream;
        for (int i = 0; i < code_size; i++) {
            auto x = uint64_to_array(m_ROM->microcodeWord(i));
            codeStream.write(reinterpret_cast<const char *>(x.data()), x.size());
        }
        code = codeStream.str();
    }

    width = cbor_encode_bytestring_start(code.size(), buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);
    output.write(code.data(), code.size());
}

void K584DataAdapter::saveComments(std::ostream &output)
{
    static const std::string comments_str("comments");
    uint8_t buf[32] = {0};
    size_t width;

    width = cbor_encode_string_start(comments_str.size(), buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);
    output.write(comments_str.data(), comments_str.size());

    width = cbor_encode_map_start(m_ROM->commentedWordsCount(), buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        std::string comment = m_ROM->comment(i);
        if (!comment.empty()) {
            width = cbor_encode_uint(i, buf, 32);
            output.write(reinterpret_cast<const char *>(buf), width);

            width = cbor_encode_string_start(comment.size(), buf, 32);
            output.write(reinterpret_cast<const char *>(buf), width);
            output.write(comment.data(), comment.size());
        }
    }
}

void K584DataAdapter::saveBreakpoints(std::ostream &output)
{
    static const std::string breakpoints_str("breakpoints");
    uint8_t buf[32] = {0};
    size_t width;

    width = cbor_encode_string_start(breakpoints_str.size(), buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);
    output.write(breakpoints_str.data(), breakpoints_str.size());

    width = cbor_encode_array_start(m_ROM->breakpointsCount(), buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);

    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        if (m_ROM->breakpoint(i)) {
            width = cbor_encode_uint(i, buf, 32);
            output.write(reinterpret_cast<const char *>(buf), width);
        }
    }
}

void K584DataAdapter::saveCodeSection(std::ostream &output)
{
    int map_entries_count = 1;
    bool has_comments = (m_ROM->commentedWordsCount() > 0);
    bool has_breakpoints = (m_ROM->breakpointsCount() > 0);

    if (has_comments)
        map_entries_count++;
    if (has_breakpoints)
        map_entries_count++;

    uint8_t buf[32] = {0};
    size_t width;

    width = cbor_encode_tag(TAG_K584_CODE, buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);

    width = cbor_encode_map_start(map_entries_count, buf, 32);
    output.write(reinterpret_cast<const char *>(buf), width);

    saveMicrocode(output);
    if (has_comments)
        saveComments(output);
    if (has_breakpoints)
        saveBreakpoints(output);
}

void K584DataAdapter::saveData(const std::filesystem::path &outputPath)
{
    std::random_device rd;
    std::uniform_int_distribution<uint32_t> dist;
    std::filesystem::path tempPath;

    do {
        auto temp_id = dist(rd);
        std::ostringstream name;

        name << std::hex << std::setw(8) << std::setfill('0') << std::uppercase << temp_id;
        name << std::nouppercase << std::dec << ".tmp";

        tempPath = outputPath.parent_path() / name.str();
    }
    while (std::filesystem::exists(tempPath));

    try {
        uint8_t buf[16] = {0};
        size_t result;
        std::ofstream output(tempPath, std::ios::binary);
        output.exceptions(output.failbit | output.badbit);

        result = cbor_encode_tag(TAG_CBOR, buf, 16);
        output.write(reinterpret_cast<const char *>(buf), result);

        result = cbor_encode_array_start(3, buf, 16);
        output.write(reinterpret_cast<const char *>(buf), result);

        saveHeader(output);
        savePackingDescriptors(output);
        saveCodeSection(output);
    }
    catch(...) {
        std::filesystem::remove(tempPath);
        throw;
    }

    std::filesystem::rename(tempPath, outputPath);
}
