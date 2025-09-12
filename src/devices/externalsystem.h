#ifndef EXTERNALSYSTEM_H
#define EXTERNALSYSTEM_H

#include "commanddecoder.h"
#include "device.h"
#include "singlepin.h"

#include <sigc++/signal.h>

namespace ObjectID {
const int Device_External = 5;
const ObjectID Device_External_Ready_Decoder = Create(Device_External, Type::CommandFieldDecoder, 1);
const ObjectID Device_External_TX_Decoder = Create(Device_External, Type::CommandFieldDecoder, 2);
const ObjectID Device_External_DRA_Decoder = Create(Device_External, Type::CommandFieldDecoder, 3);
};

class ExternalSystem : public Device
{
private:
    bool m_ReadyPrev = false;
    bool m_ReadyCurrent = false;

    bool m_WantsInput = false;

    std::shared_ptr<SinglePin> m_Ready;
    std::shared_ptr<SinglePin> m_TX;
    std::shared_ptr<SinglePin> m_DRA;
    std::shared_ptr<SinglePin> m_DTA;

    std::shared_ptr<SinglePin> m_DS;
    std::shared_ptr<PinGroup> m_Data;

    std::shared_ptr<BooleanCommandDecoder> m_ReadyDecoder;
    std::shared_ptr<BooleanCommandDecoder> m_TXDecoder;
    std::shared_ptr<BooleanCommandDecoder> m_DRADecoder;

public:
    ExternalSystem();

    std::string name() const override {
        return "Внешняя система";
    }

    std::vector<std::shared_ptr<SinglePin>> inputs() const override {
        return {m_Ready, m_TX, m_DRA, m_Data};
    }

    std::vector<std::shared_ptr<SinglePin>> outputs() const override {
        return {m_DS, m_DTA, m_Data};
    }

    std::vector<std::shared_ptr<Register>> registers() const override {
        return {};
    }

    std::shared_ptr<CommandDecoder> command() const override {
        return std::shared_ptr<CommandDecoder>();
    }

    std::vector<std::shared_ptr<NamedValue>> deviceState() const override {
        return {};
    }

    std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override {
        return {m_Ready, m_TX, m_DRA};
    }

    std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override {
        return {m_ReadyDecoder, m_TXDecoder, m_DRADecoder};
    }

    bool execute() override;

    void reset() override {
        m_ReadyPrev = m_ReadyCurrent = false;
        m_Ready->reset();
        m_TX->reset();
        m_DRA->reset();
        m_Data->reset();
        m_DS->reset();
        m_DTA->reset();
    }

    std::shared_ptr<PinGroup> dataBus() const {
        return m_Data;
    }

    std::shared_ptr<SinglePin> ready() const {
        return m_Ready;
    }

    std::shared_ptr<SinglePin> dataTransmission() const {
        return m_TX;
    }

    std::shared_ptr<SinglePin> dataReceivingAcknowledgement() const {
        return m_DRA;
    }

    std::shared_ptr<SinglePin> dataTransmissionAcknowledgement() const {
        return m_DTA;
    }

    std::shared_ptr<SinglePin> dataStrobe() const {
        return m_DS;
    }

    bool givesData() const {
        return m_WantsInput;
    }

    bool takesData() const {
        return m_DTA->value();
    }

    void setData(unsigned data);

    void resetData() {
        m_DS->reset();
        m_DTA->reset();
        m_Data->reset();
    }

    sigc::signal<void(unsigned)> hasOutput;
};

#endif
