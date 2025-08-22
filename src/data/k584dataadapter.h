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

#ifndef K584DATAADAPTER_H
#define K584DATAADAPTER_H

#include "devices/readonlymemory.h"
#include "devices/fullmicrocodeworddecoder.h"

#include <cbor.h>

#include <QCborArray>
#include <QCborMap>
#include <QCborValue>
#include <QCborStreamReader>
#include <QCborStreamWriter>

#include <map>

#include <QObject>

class K584DataAdapter : public QObject
{
    Q_OBJECT
    using ObjID = ObjectID::ObjectID;
    struct PackingDescriptor {
        CodeWord mask;
        int shift;
    };

    ReadOnlyMemory *m_ROM;
    FullMicrocodeWordDecoder *m_Decoder;
    quint64 m_version;
    std::map<ObjID, PackingDescriptor> m_packingDescriptors;

    void loadAllSections(cbor_item_t *item);

    void loadHeader(cbor_item_t *item);
    void loadPackingDescriptors(cbor_item_t *item);
    void loadCodeSection(cbor_item_t *item);

    void loadMicrocode(cbor_item_t *item);
    void loadComments(cbor_item_t *item);
    void loadBreakpoints(cbor_item_t *item);

    void saveHeader(QCborStreamWriter &writer);
    void savePackingDescriptors(QCborStreamWriter &writer);
    void saveCodeSection(QCborStreamWriter &writer);

    void saveMicrocode(QCborStreamWriter &writer);
    void saveComments(QCborStreamWriter &writer);
    void saveBreakpoints(QCborStreamWriter &writer);

public:
    K584DataAdapter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder, QObject *parent=nullptr);

    void loadData(QIODevice *input);
    void saveData(QIODevice *output);
};

#endif // K584DATAADAPTER_H
