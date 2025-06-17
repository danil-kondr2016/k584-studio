#ifndef BT_H
#define BT_H

#include "device.h"

#include "register.h"
#include "singlepin.h"
#include "commanddecoder.h"
#include "btcommand.h"

#include "objectid.h"

namespace ObjectID {
const int Device_BT = 4;
}

class BusTransceiver : public Device
{
private:
    std::shared_ptr<Register> m_R1, m_R2;
    std::shared_ptr<PinGroup> m_M1, m_M2, m_M3;
    std::shared_ptr<PinGroup> m_MI;
    std::shared_ptr<SinglePin> m_DTM, m_DRA;

    std::shared_ptr<CommandDecoder> m_CommandDecoder;

    bool executeNanoinstruction(BTCommand::Nanoinstruction &instr);
public:
    BusTransceiver();

    std::string name() const override {
        return "БМПП";
    }

    std::vector<std::shared_ptr<SinglePin>> inputs() const override {
        return {m_M1, m_M2, m_M3, m_DRA};
    }

    std::vector<std::shared_ptr<SinglePin>> outputs() const override {
        return {m_M1, m_M2, m_M3, m_DTM};
    }

    std::vector<std::shared_ptr<Register>> registers() const override {
        return {m_R1, m_R2};
    }

    std::shared_ptr<CommandDecoder> command() const override {
        return m_CommandDecoder;
    }

    std::vector<std::shared_ptr<NamedValue>> deviceState() const override {
        return {m_M1, m_M2, m_M3, m_MI, m_DTM, m_DRA, m_R1, m_R2};
    }

    std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override {
        return {m_MI};
    }

    std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override {
        return {m_CommandDecoder};
    }

    bool execute() override;

    void reset() override {
        m_MI->reset();
        m_M1->reset();
        m_M2->reset();
        m_M3->reset();
        m_R1->reset();
        m_R2->reset();
        m_DTM->reset();
        m_DRA->reset();
    }

    std::shared_ptr<PinGroup> M1() const {
        return m_M1;
    }

    std::shared_ptr<PinGroup> M2() const {
        return m_M2;
    }

    std::shared_ptr<PinGroup> M3() const {
        return m_M3;
    }

    std::shared_ptr<PinGroup> MI() const {
        return m_MI;
    }

    std::shared_ptr<SinglePin> dataTransmissionMaintenance() const {
        return m_DTM;
    }

    std::shared_ptr<SinglePin> dataReceivingAcknowledgement() const {
        return m_DRA;
    }
};

#endif // BT_H
