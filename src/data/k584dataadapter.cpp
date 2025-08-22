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

#include "k584dataadapter.h"

#include "invalidformaterror.h"
#include "toobigfileerror.h"

#include <limits>

#include <QtEndian>
#include <QIODevice>

#include <cbor.h>

constexpr QCborTag TAG_K584_HEAD = QCborTag(0x6B35383468656164ULL);
constexpr QCborTag TAG_K584_DEC = QCborTag(0x6B35383464656320ULL);
constexpr QCborTag TAG_K584_CODE = QCborTag(0x6B353834636F6465ULL);
constexpr QCborTag TAG_UINT64LE_ARRAY = QCborTag(71ULL);

/*
 * ; CDDL scheme for K584 file format
 * FILE = #6.55799(k584-data)
 *
 * ta-uint64le = #6.71(bstr)
 * address = 0..1023
 * k584-data = [k584-header, * any, k584-packing, * any, k584-code, * any]
 * k584-header = #6.7725142533564883300({version: uint .ge 1})   ; 'k584head' tag
 * k584-packing = #6.7725142533497774880({uint => [uint, uint]}) ; 'k584dec ' tag
 * k584-code = #6.7725142533481653349({                          ; 'k584code' tag
 *   code: (ta-uint64le / bytes) .size 0..8192,
 *   ? comments: {* address => text},
 *   ? breakpoints: [* address]
 * })
 */

K584DataAdapter::K584DataAdapter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder, QObject *parent)
    : m_ROM(rom), m_Decoder(decoder), QObject(parent)
{}

static QString get_qstring_from_item(cbor_item_t *item)
{
    QByteArray stringData;

    if (cbor_string_is_indefinite(item)) {
        size_t chunksCount = cbor_string_chunk_count(item);
        cbor_item_t **chunks = cbor_string_chunks_handle(item);

        for (size_t i = 0; i < chunksCount; i++) {
            size_t handleSize = cbor_bytestring_length(chunks[i]);
            auto handle = cbor_bytestring_handle(chunks[i]);
            stringData.append(QByteArrayView(handle, handleSize));
        }
    }
    else {
        size_t handleSize = cbor_bytestring_length(item);
        auto handle = cbor_bytestring_handle(item);
        stringData.append(QByteArrayView(handle, handleSize));
    }

    QUtf8StringView stringView(stringData);
    return stringView.toString();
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
                QString key_str = get_qstring_from_item(key);
                if (key_str == "version") {
                    auto value = pair.value;
                    if (cbor_isa_uint(value)) {
                        m_version = cbor_get_uint64(value);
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
            auto pair = mapElements[i];
            auto key = pair.key;
            auto value = pair.value;

            ObjID object;
            CodeWord mask;
            int shift;

            if (cbor_isa_uint(key)) {
                uint64_t number = cbor_get_uint64(key);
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
                    mask = cbor_get_uint64(mask_shift[0]);
                }
                else {
                    valid = false;
                    break;
                }

                if (cbor_isa_uint(mask_shift[1])) {
                    shift = cbor_get_uint32(mask_shift[1]);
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

        QByteArray code;
        if (cbor_bytestring_is_indefinite(item1)) {
            size_t chunksCount = cbor_bytestring_chunk_count(item1);
            cbor_item_t **chunks = cbor_bytestring_chunks_handle(item1);

            for (size_t i = 0; i < chunksCount; i++) {
                size_t handleSize = cbor_bytestring_length(chunks[i]);
                auto handle = cbor_bytestring_handle(chunks[i]);
                code.append(QByteArrayView(handle, handleSize));
            }
        }
        else {
            size_t handleSize = cbor_bytestring_length(item1);
            auto handle = cbor_bytestring_handle(item1);
            code.append(QByteArrayView(handle, handleSize));
        }

        QDataStream stream(&code, QIODeviceBase::ReadOnly);
        stream.setByteOrder(QDataStream::LittleEndian);
        int address = 0;

        do {
            quint64 instruction, codeWord;
            std::map<ObjID, CodeWord> unpacked;

            stream >> instruction;
            for (auto iter = m_packingDescriptors.cbegin(); iter != m_packingDescriptors.cend(); iter++) {
                ObjID objectId = iter->first;
                PackingDescriptor descriptor = iter->second;
                unpacked[objectId] = (instruction >> descriptor.shift) & descriptor.mask;
            }

            codeWord = m_Decoder->value(unpacked);
            m_ROM->setMicrocodeWord(address, codeWord);
            address++;
        }
        while (!stream.atEnd() && address < N_INSTRUCTIONS);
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
            auto value = cbor_get_uint64(key);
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
            QString comment = get_qstring_from_item(value);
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

        uint64_t address = cbor_get_uint64(arrayItems[i]);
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
                QString key_str = get_qstring_from_item(key);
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

void K584DataAdapter::loadData(QIODevice *input)
{
    if (input->isSequential()) {
        throw InvalidFormatError("sequential file");
    }

    if (input->size() > 100LL*1024*1024) {
        throw TooBigFileError("Too big file: size of input is more than 100 MB");
    }

    cbor_item_t *cbor = nullptr;

    try {
        {
            QByteArray data = input->readAll();

            struct cbor_load_result result = {0};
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

void K584DataAdapter::saveHeader(QCborStreamWriter &writer)
{
    writer.append(TAG_K584_HEAD);
    writer.startMap(1);
    writer.append(QString("version"));
    writer.append(1);
    writer.endMap();
}

void K584DataAdapter::savePackingDescriptors(QCborStreamWriter &writer)
{
    writer.append(TAG_K584_DEC);

    int count = m_Decoder->fieldCount();
    writer.startMap(count);
    for (int i = 0; i < count; i++) {
        ObjID objectId = m_Decoder->fieldIdAt(i);
        writer.append(static_cast<std::underlying_type<ObjID>::type>(objectId));
        writer.startArray(2);
        writer.append(m_Decoder->fieldMask(objectId));
        writer.append(m_Decoder->fieldShift(objectId));
        writer.endArray();
    }
    writer.endMap();
}

void K584DataAdapter::saveMicrocode(QCborStreamWriter &writer)
{
    int code_size = 0;
    CodeWord default_code_word = m_Decoder->defaultValue();
    code_size = N_INSTRUCTIONS;
    for (; code_size > 0; code_size--)
        if (m_ROM->microcodeWord(code_size - 1) != default_code_word)
            break;

    writer.append(QString("code"));
    writer.append(TAG_UINT64LE_ARRAY);

    QByteArray code;
    QDataStream codeStream(&code, QIODeviceBase::WriteOnly);
    codeStream.setByteOrder(QDataStream::LittleEndian);
    for (int i = 0; i < code_size; i++) {
        codeStream << m_ROM->microcodeWord(i);
    }
    writer.append(code);
}

void K584DataAdapter::saveComments(QCborStreamWriter &writer)
{
    writer.append(QString("comments"));
    writer.startMap(m_ROM->commentedWordsCount());
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        QString comment = m_ROM->comment(i);
        if (!comment.isEmpty()) {
            writer.append(i);
            writer.append(comment);
        }
    }
    writer.endMap();
}

void K584DataAdapter::saveBreakpoints(QCborStreamWriter &writer)
{
    writer.append(QString("breakpoints"));
    writer.startArray(m_ROM->breakpointsCount());
    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        if (m_ROM->breakpoint(i))
            writer.append(i);
    }
    writer.endArray();
}

void K584DataAdapter::saveCodeSection(QCborStreamWriter &writer)
{
    int map_entries_count = 1;
    bool has_comments = (m_ROM->commentedWordsCount() > 0);
    bool has_breakpoints = (m_ROM->breakpointsCount() > 0);

    if (has_comments)
        map_entries_count++;
    if (has_breakpoints)
        map_entries_count++;

    writer.append(TAG_K584_CODE);
    writer.startMap(map_entries_count);
    saveMicrocode(writer);
    if (has_comments)
        saveComments(writer);
    if (has_breakpoints)
        saveBreakpoints(writer);
    writer.endMap();
}

void K584DataAdapter::saveData(QIODevice *output)
{
    QCborStreamWriter writer(output);

    writer.append(QCborKnownTags::Signature);
    writer.startArray(3);
    saveHeader(writer);
    savePackingDescriptors(writer);
    saveCodeSection(writer);
    writer.endArray();
}
