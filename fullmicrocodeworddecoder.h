#ifndef FULLMICROCODEWORDDECODER_H
#define FULLMICROCODEWORDDECODER_H

#include <QObject>
#include <QCborValue>

#include <vector>
#include <map>
#include <memory>

#include "commanddecoder.h"

class FullMicrocodeWordDecoder : public QObject
{
    Q_OBJECT

    struct PackingDescriptor {
        std::uint64_t mask;
        int shift;
    };

    std::map<std::uint64_t, int> m_commandDecoderPositions;
    std::vector<std::uint64_t> m_commandDecoderIds;
    std::map<std::uint64_t, PackingDescriptor> m_packingDescriptors;
    std::map<std::uint64_t, std::shared_ptr<CommandDecoder>> m_deviceCommandDecoders;
public:
    FullMicrocodeWordDecoder(QObject *parent=nullptr)
        : QObject(parent)
    {}
    
    int width() const {
        int result = 0;
        for (std::pair<std::uint64_t, std::shared_ptr<CommandDecoder>> field: m_deviceCommandDecoders)
            result += field.second->width();
        
        return result;
    }
    
    int fieldCount() const {
        return m_deviceCommandDecoders.size();
    }

    std::weak_ptr<CommandDecoder> field(std::uint64_t objectId) const {
        return m_deviceCommandDecoders.at(objectId);
    }

    std::weak_ptr<CommandDecoder> fieldAt(int index) const {
        return m_deviceCommandDecoders.at(m_commandDecoderIds[index]);
    }
    
    std::uint64_t fieldIdAt(int index) const {
        return m_commandDecoderIds[index];
    }

    std::uint64_t fieldMask(std::uint64_t objectId) const {
        return m_packingDescriptors.at(objectId).mask;
    }

    int fieldShift(std::uint64_t objectId) const {
        return m_packingDescriptors.at(objectId).shift;
    }

    int objectIdPosition(std::uint64_t objectId) const {
        return m_commandDecoderPositions.at(objectId);
    }

    void addField(std::shared_ptr<CommandDecoder> field) {
        if (width() + field->width() > 64)
            throw std::runtime_error("command word width will exceed 64 bits");
        
        int fieldWidth = field->width();
        for (std::pair<std::uint64_t const, PackingDescriptor> &packing: m_packingDescriptors) {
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

        if (totalWidth > 64)
            throw std::runtime_error("command word width will exceed 64 bits");

        for (std::shared_ptr<CommandDecoder> field : fields) {
            addField(field);
        }
    }
    
    std::uint64_t value(const std::map<std::uint64_t, std::uint64_t> &deviceCommandValues) const
    {
        std::uint64_t result = 0;
        
        for (std::pair<std::uint64_t, std::uint64_t> value : deviceCommandValues) {
            PackingDescriptor packing = m_packingDescriptors.at(value.first);
            result |= (value.second & packing.mask) << packing.shift;
        }
        
        return result;
    }
    
    std::uint64_t defaultValue() const
    {
        std::uint64_t result = 0;

        for (std::pair<std::uint64_t, std::shared_ptr<CommandDecoder>> decoder : m_deviceCommandDecoders) {
            PackingDescriptor packing = m_packingDescriptors.at(decoder.first);
            result |= (decoder.second->defaultValue() & packing.mask) << packing.shift;
        }

        return result;
    }
    
    std::map<std::uint64_t, std::uint64_t> decodeValues(std::uint64_t codeword) const
    {
        int i = 0;
        
        int totalWidth = width();
        std::map<std::uint64_t, std::uint64_t> result;
        for (std::pair<std::uint64_t, PackingDescriptor> packing : m_packingDescriptors) {
            result[packing.first] = (codeword >> packing.second.shift) & packing.second.mask;
        }
        
        return result;
    }

    QCborValue serialize() const;
};

#endif // FULLMICROCODEWORDDECODER_H
