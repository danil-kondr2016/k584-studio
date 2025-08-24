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

#include "iodevice.h"

#include "devices/readonlymemory.h"
#include "devices/fullmicrocodeworddecoder.h"

#include <QIODevice>

#include <cbor.h>

#include <map>

class K584DataAdapter
{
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

    void saveHeader(IODevice *output);
    void savePackingDescriptors(IODevice *output);
    void saveCodeSection(IODevice *output);

    void saveMicrocode(IODevice *output);
    void saveComments(IODevice *output);
    void saveBreakpoints(IODevice *output);

public:
    K584DataAdapter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder);

    void loadData(IODevice *input);
    void saveData(IODevice *output);
};

#endif // K584DATAADAPTER_H
