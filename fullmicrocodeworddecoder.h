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

#ifndef FULLMICROCODEWORDDECODER_H
#define FULLMICROCODEWORDDECODER_H

#include <QObject>
#include <QCborValue>

#include <vector>
#include <map>
#include <memory>

#include "commanddecoder.h"
#include "objectid.h"

#include "codeword.h"

class FullMicrocodeWordDecoder : public QObject
{
    Q_OBJECT

    using ObjID = ObjectID::ObjectID;
    struct PackingDescriptor {
        CodeWord mask;
        int shift;
    };

    std::map<ObjID, int> m_commandDecoderPositions;
    std::vector<ObjID> m_commandDecoderIds;
    std::map<ObjID, PackingDescriptor> m_packingDescriptors;
    std::map<ObjID, std::shared_ptr<CommandDecoder>> m_deviceCommandDecoders;
public:
    FullMicrocodeWordDecoder(QObject *parent=nullptr)
        : QObject(parent)
    {}
    
    int width() const {
        int result = 0;
        for (std::pair<ObjID, std::shared_ptr<CommandDecoder>> field: m_deviceCommandDecoders)
            result += field.second->width();
        
        return result;
    }
    
    int fieldCount() const {
        return m_deviceCommandDecoders.size();
    }

    std::weak_ptr<CommandDecoder> field(ObjID objectId) const {
        return m_deviceCommandDecoders.at(objectId);
    }

    std::weak_ptr<CommandDecoder> fieldAt(int index) const {
        return m_deviceCommandDecoders.at(m_commandDecoderIds[index]);
    }
    
    ObjID fieldIdAt(int index) const {
        return m_commandDecoderIds[index];
    }

    CodeWord fieldMask(ObjID objectId) const {
        return m_packingDescriptors.at(objectId).mask;
    }

    int fieldShift(ObjID objectId) const {
        return m_packingDescriptors.at(objectId).shift;
    }

    int objectIdPosition(ObjID objectId) const {
        return m_commandDecoderPositions.at(objectId);
    }

    void addField(std::shared_ptr<CommandDecoder> field) {
        if (width() + field->width() > CODEWORD_WIDTH)
            throw std::runtime_error("command word width will exceed 64 bits");
        
        int fieldWidth = field->width();
        for (std::pair<ObjID const, PackingDescriptor> &packing: m_packingDescriptors) {
            packing.second.shift += fieldWidth;
        }

        int count = m_deviceCommandDecoders.size();
        m_packingDescriptors[field->objectId()] = PackingDescriptor{
            (std::uint64_t(1) << fieldWidth) - 1, 0
        };
        m_commandDecoderPositions[field->objectId()] = count;
        m_commandDecoderIds.push_back(field->objectId());
        m_deviceCommandDecoders[field->objectId()] = field;
    }

    void addFields(std::vector<std::shared_ptr<CommandDecoder>> fields) {
        int totalWidth = width();
        for (std::shared_ptr<CommandDecoder> field : fields)
            totalWidth += field->width();

        if (totalWidth > CODEWORD_WIDTH)
            throw std::runtime_error("command word width will exceed 64 bits");

        for (std::shared_ptr<CommandDecoder> field : fields) {
            addField(field);
        }
    }
    
    std::uint64_t value(const std::map<ObjID, CodeWord> &deviceCommandValues) const
    {
        std::uint64_t result = 0;
        
        for (std::pair<ObjID, CodeWord> value : deviceCommandValues) {
            PackingDescriptor packing = m_packingDescriptors.at(value.first);
            result |= (value.second & packing.mask) << packing.shift;
        }
        
        return result;
    }
    
    CodeWord defaultValue() const
    {
        CodeWord result = 0;

        for (std::pair<ObjID, std::shared_ptr<CommandDecoder>> decoder : m_deviceCommandDecoders) {
            PackingDescriptor packing = m_packingDescriptors.at(decoder.first);
            result |= (decoder.second->defaultValue() & packing.mask) << packing.shift;
        }

        return result;
    }
    
    std::map<ObjID, CodeWord> decodeValues(CodeWord codeword) const
    {
        int i = 0;
        
        std::map<ObjID, CodeWord> result;
        for (std::pair<ObjID, PackingDescriptor> packing : m_packingDescriptors) {
            result[packing.first] = (codeword >> packing.second.shift) & packing.second.mask;
        }
        
        return result;
    }

    QCborValue serialize() const;
};

#endif // FULLMICROCODEWORDDECODER_H
