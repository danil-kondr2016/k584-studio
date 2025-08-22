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
#include <limits>
#include <QtEndian>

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
 * k584-data = [k584-header, k584-packing, k584-code]
 * k584-header = #6.7725142533564883300({version: uint .gt 1})   ; 'k584head' tag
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

void K584DataAdapter::loadHeader(QCborStreamReader &reader)
{
    if (reader.lastError() == QCborError::NoError && reader.isMap()) {
        reader.enterContainer();
        while (reader.lastError() == QCborError::NoError && reader.hasNext()) {
            if (reader.isString()) {
                QCborStreamReader::StringResult<QString> result = reader.readString();
                if (result.status != QCborStreamReader::Ok)
                    throw InvalidFormatError("invalid format");

                reader.next();
                if (result.data == "version") {
                    if (reader.lastError() == QCborError::NoError && reader.isUnsignedInteger())
                        m_version = reader.toInteger();
                    else
                        throw InvalidFormatError("invalid format");
                }
                else if (reader.lastError() != QCborError::NoError)
                    throw InvalidFormatError("invalid format");

                reader.next();
            }
            else {
                reader.next();
                reader.next();
            }
        }
        if (reader.lastError() != QCborError::NoError)
            throw InvalidFormatError("invalid format");

        reader.leaveContainer();
    }
    else throw InvalidFormatError("invalid format");
}

void K584DataAdapter::loadPackingDescriptors(QCborStreamReader &reader)
{
    m_packingDescriptors.clear();
    if (reader.lastError() == QCborError::NoError && reader.isMap()) {
        reader.enterContainer();

        while (reader.lastError() == QCborError::NoError && reader.hasNext()) {
            ObjID object;
            CodeWord mask;
            int shift;

            // key
            if (reader.isUnsignedInteger()) {
                quint64 number = reader.toUnsignedInteger();
                if (number >= std::numeric_limits<std::underlying_type<ObjID>::type>::max())
                    throw InvalidFormatError("invalid format");
                object = ObjID(reader.toUnsignedInteger());
            }
            else throw InvalidFormatError("invalid format");

            reader.next();
            // value
            if (reader.isArray() && reader.isLengthKnown() && reader.length() == 2) {
                reader.enterContainer();
                if (reader.isUnsignedInteger()) {
                    mask = reader.toUnsignedInteger();
                    reader.next();
                }
                else throw InvalidFormatError("invalid format");

                if (reader.isUnsignedInteger()) {
                    shift = reader.toUnsignedInteger();
                    reader.next();
                }

                m_packingDescriptors[object].mask = mask;
                m_packingDescriptors[object].shift = shift;

                reader.leaveContainer();
            }
        }
        if (reader.lastError() != QCborError::NoError)
            throw InvalidFormatError("invalid format");

        reader.leaveContainer();
    }
    else throw InvalidFormatError("invalid format");
}

void K584DataAdapter::loadMicrocode(QCborStreamReader &reader)
{
    if (reader.lastError() == QCborError::NoError) {
        bool isTagged = (reader.isTag() && reader.toTag() == TAG_UINT64LE_ARRAY);
        bool isArray = (reader.isByteArray());
        if (isTagged) {
            reader.next();
            isArray = reader.isByteArray();
        }

        if (isArray) {
            QCborStreamReader::StringResult<qsizetype> result;
            int address = 0;
            do {
                quint64 item, instruction, codeWord;
                std::map<ObjID, CodeWord> unpacked;

                result = reader.readStringChunk(reinterpret_cast<char *>(&item), sizeof(quint64));
                if (result.status == QCborStreamReader::Ok && result.data == 8) {
                    instruction = qFromLittleEndian(item);

                    for (auto iter = m_packingDescriptors.cbegin(); iter != m_packingDescriptors.cend(); iter++) {
                        ObjID objectId = iter->first;
                        PackingDescriptor descriptor = iter->second;
                        unpacked[objectId] = (instruction >> descriptor.shift) & descriptor.mask;
                    }

                    codeWord = m_Decoder->value(unpacked);
                    m_ROM->setMicrocodeWord(address, codeWord);
                    address++;
                }
            }
            while (result.status == QCborStreamReader::Ok && address < N_INSTRUCTIONS);
        }
        else throw InvalidFormatError("invalid format");
    }
    else throw InvalidFormatError("invalid format");
}

void K584DataAdapter::loadComments(QCborStreamReader &reader)
{
    if (reader.lastError() == QCborError::NoError && reader.isMap()) {
        reader.enterContainer();
        while (reader.lastError() == QCborError::NoError && reader.hasNext()) {
            if (reader.isUnsignedInteger()) {
                quint64 address = reader.toUnsignedInteger();
                if (address >= N_INSTRUCTIONS)
                    throw InvalidFormatError("invalid format");

                reader.next();
                if (!reader.isString())
                    throw InvalidFormatError("invalid format");
                QCborStreamReader::StringResult<QString> comment = reader.readString();
                if (comment.status != QCborStreamReader::Ok)
                    throw InvalidFormatError("invalid format");

                m_ROM->setComment(address, comment.data);
                reader.next();
            }
            else throw InvalidFormatError("invalid format");
        }
        if (reader.lastError() != QCborError::NoError)
            throw InvalidFormatError("invalid format");
        reader.leaveContainer();
    }
    else throw InvalidFormatError("invalid format");
}

void K584DataAdapter::loadBreakpoints(QCborStreamReader &reader)
{
    if (reader.lastError() == QCborError::NoError && reader.isArray()) {
        reader.enterContainer();
        while (reader.lastError() == QCborError::NoError && reader.hasNext()) {
            if (!reader.isUnsignedInteger())
                throw InvalidFormatError("invalid format");

            quint64 address = reader.toUnsignedInteger();
            m_ROM->setBreakpoint(address);
            reader.next();
        }
        if (reader.lastError() != QCborError::NoError)
            throw InvalidFormatError("invalid format");
        reader.leaveContainer();
    }
}

void K584DataAdapter::loadCodeSection(QCborStreamReader &reader)
{
    if (reader.lastError() == QCborError::NoError && reader.isMap()) {
        reader.enterContainer();

        while (reader.lastError() == QCborError::NoError && reader.hasNext()) {
            if (reader.isString()) {
                QCborStreamReader::StringResult<QString> result = reader.readString();
                if (result.status != QCborStreamReader::Ok)
                    throw InvalidFormatError("invalid format");

                reader.next();

                if (result.data == "code") {
                    loadMicrocode(reader);
                }
                else if (result.data == "comments") {
                    loadComments(reader);
                }
                else if (result.data == "breakpoints") {
                    loadBreakpoints(reader);
                }
                else if (reader.lastError() != QCborError::NoError)
                    throw InvalidFormatError("invalid format");
            }
            else {
                reader.next();
                reader.next();
            }
        }
        if (reader.lastError() != QCborError::NoError)
            throw InvalidFormatError("invalid format");

        reader.leaveContainer();
    }
    else throw InvalidFormatError("invalid format");
}

void K584DataAdapter::loadData(QIODevice *input)
{
    QCborStreamReader reader(input);

    m_ROM->clearCode(m_Decoder->defaultValue());

    if (reader.isTag() && reader.toTag() == QCborKnownTags::Signature) {
        reader.next();

        if (reader.isArray()) {
            reader.enterContainer();

            int mandatoryRead = 0;
            while (reader.lastError() == QCborError::NoError && reader.hasNext()) {
                if (!reader.isTag()) {
                    reader.next();
                    continue;
                }

                QCborTag tag = reader.toTag();
                reader.next();
                switch (mandatoryRead) {
                case 0:
                    if (tag == TAG_K584_HEAD) {
                        loadHeader(reader);
                        mandatoryRead = 1;
                    }
                    else throw InvalidFormatError("invalid format");
                    break;
                case 1:
                    if (tag == TAG_K584_DEC) {
                        loadPackingDescriptors(reader);
                        mandatoryRead = 2;
                    }
                    break;
                case 2:
                    if (tag == TAG_K584_CODE) {
                        loadCodeSection(reader);
                        mandatoryRead = 3;
                    }
                    break;
                default:;
                }
            }
            if (reader.lastError() != QCborError::NoError)
                throw InvalidFormatError("invalid format");
            reader.leaveContainer();
        }
        else throw InvalidFormatError("invalid format");
    }
    else throw InvalidFormatError("invalid format");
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
