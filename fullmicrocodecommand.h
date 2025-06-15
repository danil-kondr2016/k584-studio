#ifndef FULLMICROCODECOMMAND_H
#define FULLMICROCODECOMMAND_H

#include <vector>
#include <memory>

#include "commanddecoder.h"

class FullMicrocodeCommand
{
private:
    std::vector<std::shared_ptr<CommandDecoder>> m_deviceCommands;
public:
    FullMicrocodeCommand()
    {}
    
    int width() const {
        int result = 0;
        for (std::shared_ptr<CommandDecoder> field: m_deviceCommands)
            result += field->width();
        
        return result;
    }
    
    int fieldCount() const {
        return m_deviceCommands.size();
    }
    
    std::weak_ptr<CommandDecoder> field(int index) const {
        return m_deviceCommands[index];
    }
    
    void addField(std::shared_ptr<CommandDecoder> field) {
        if (width() + field->width() > 64)
            throw std::runtime_error("command word width will exceed 64 bits");
        
        m_deviceCommands.push_back(field);
    }
    
    std::uint64_t value(const std::vector<std::uint64_t> &deviceCommandValues) const
    {
        std::uint64_t result = 0;
        
        for (int i = 0; i < deviceCommandValues.size() && i < m_deviceCommands.size(); i++) {
            int w = m_deviceCommands[i]->width();
            std::uint64_t mask = (std::uint64_t(1) << w) - 1;
            
            result <<= w;
            result |= deviceCommandValues[i] & mask;
        }
        
        return result;
    }
    
    void decodeValues(std::uint64_t codeword, const std::vector<std::shared_ptr<NamedValue>> &inputValues) const
    {
        int i = 0;
        
        int totalWidth = width();
        for (int i = 0; i < inputValues.size() && i < m_deviceCommands.size(); i++) {
            int devWidth = m_deviceCommands[i]->width();
            
            std::uint64_t mask = ((std::uint64_t(1) << (totalWidth - devWidth)) - 1);
            inputValues[i]->setValue((codeword >> (totalWidth - devWidth)) & mask);
            totalWidth -= devWidth;
        }
    }
    
    std::vector<std::uint64_t> decodeValues(std::uint64_t codeword) const
    {
        int i = 0;
        
        int totalWidth = width();
        std::vector<std::uint64_t> result;
        for (int i = 0; i < m_deviceCommands.size(); i++) {
            int devWidth = m_deviceCommands[i]->width();
            std::uint64_t codewordMask = (std::uint64_t(1) << totalWidth) - 1;
            std::uint64_t afterMask = (std::uint64_t(1) << (totalWidth - devWidth)) - 1;
            std::uint64_t mask = codewordMask & ~afterMask;
            
            result.push_back((codeword & mask) >> (totalWidth - devWidth));
            totalWidth -= devWidth;
        }
        
        return result;
    }
};

#endif // FULLMICROCODECOMMAND_H
