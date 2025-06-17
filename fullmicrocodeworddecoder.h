#ifndef FULLMICROCODEWORDDECODER_H
#define FULLMICROCODEWORDDECODER_H

#include <QObject>

#include <vector>
#include <map>
#include <memory>

#include "commanddecoder.h"

class FullMicrocodeWordDecoder : public QObject
{
    Q_OBJECT

    std::vector<std::uint64_t> m_commandDecoderIds;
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

    std::weak_ptr<CommandDecoder> field(int index) const {
        return m_deviceCommandDecoders.at(m_commandDecoderIds[index]);
    }
    
    std::weak_ptr<CommandDecoder> fieldByObjectId(std::uint64_t objectId) const {
        return m_deviceCommandDecoders.at(objectId);
    }
    
    int objectIdPosition(std::uint64_t objectId) const {
        int pos;
        for (pos = 0; pos < m_commandDecoderIds.size(); pos++) {
            if (m_commandDecoderIds[pos] == objectId)
                break;
        }

        return pos;
    }

    void addField(std::shared_ptr<CommandDecoder> field) {
        if (width() + field->width() > 64)
            throw std::runtime_error("command word width will exceed 64 bits");
        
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
            m_commandDecoderIds.push_back(field->objectId());
            m_deviceCommandDecoders[field->objectId()] = field;
        }
    }
    
    std::uint64_t value(const std::vector<std::uint64_t> &deviceCommandValues) const
    {
        std::uint64_t result = 0;
        
        for (int i = 0; i < deviceCommandValues.size() && i < m_commandDecoderIds.size(); i++) {
            std::shared_ptr<CommandDecoder> field = m_deviceCommandDecoders.at(m_commandDecoderIds[i]);
            int w = field->width();
            std::uint64_t mask = (std::uint64_t(1) << w) - 1;
            
            result <<= w;
            result |= deviceCommandValues[i] & mask;
        }
        
        return result;
    }
    
    std::uint64_t defaultValue() const
    {
        std::vector<std::uint64_t> defaultValues;
        for (int i = 0; i < m_commandDecoderIds.size(); i++) {
            std::shared_ptr<CommandDecoder> field = m_deviceCommandDecoders.at(m_commandDecoderIds[i]);
            defaultValues.push_back(field->defaultValue());
        }

        return value(defaultValues);
    }

    void decodeValues(std::uint64_t codeword, const std::vector<std::shared_ptr<NamedValue>> &inputValues) const
    {
        int i = 0;
        
        int totalWidth = width();
        for (int i = 0; i < inputValues.size() && i < m_commandDecoderIds.size(); i++) {
            std::shared_ptr<CommandDecoder> field = m_deviceCommandDecoders.at(m_commandDecoderIds[i]);
            int devWidth = field->width();

            std::uint64_t codewordMask = (std::uint64_t(1) << totalWidth) - 1;
            std::uint64_t afterMask = (std::uint64_t(1) << (totalWidth - devWidth)) - 1;
            std::uint64_t mask = codewordMask & ~afterMask;

            std::uint64_t newValue = ((codeword & mask) >> (totalWidth - devWidth));
            inputValues[i]->setValue(newValue);
            totalWidth -= devWidth;
        }
    }
    
    std::vector<std::uint64_t> decodeValues(std::uint64_t codeword) const
    {
        int i = 0;
        
        int totalWidth = width();
        std::vector<std::uint64_t> result;
        for (int i = 0; i < m_deviceCommandDecoders.size(); i++) {
            std::shared_ptr<CommandDecoder> field = m_deviceCommandDecoders.at(m_commandDecoderIds[i]);
            int devWidth = field->width();

            std::uint64_t codewordMask = (std::uint64_t(1) << totalWidth) - 1;
            std::uint64_t afterMask = (std::uint64_t(1) << (totalWidth - devWidth)) - 1;
            std::uint64_t mask = codewordMask & ~afterMask;
            
            result.push_back((codeword & mask) >> (totalWidth - devWidth));
            totalWidth -= devWidth;
        }
        
        return result;
    }
};

#endif // FULLMICROCODEWORDDECODER_H
