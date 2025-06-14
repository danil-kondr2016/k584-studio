#include "lm.h"
#include "lmcommand.h"

LogicalMuxer::LogicalMuxer()
    : m_CO3(new SinglePin("ПАЛУ3"))
    , m_CO2(new SinglePin("ПАЛУ2"))
    , m_CO1(new SinglePin("ПАЛУ1"))
    , m_CO0(new SinglePin("ПАЛУ0"))
    , m_INV_WRLFT(new SinglePin("!СДЛ1", true))
    , m_INV_WRRT(new SinglePin("!СДП1", true))
    , m_INV_XWRLFT(new SinglePin("!СДЛ2", true))
    , m_INV_XWRRT(new SinglePin("!СДП2", true))
    , m_XWR0(new SinglePin("РРР0"))
    , m_XWR3(new SinglePin("РРР3"))
    , m_A15(new SinglePin("A15"))
    , m_B15(new SinglePin("B15"))
    , m_DT(new SinglePin("СД"))
    , m_DR(new SinglePin("ППД"))
    , m_M0(new SinglePin("M0"))
    , m_M1(new SinglePin("M1"))
    , m_MI(new PinGroup("МИ", 10))
    , m_CommandDecoder(new LMCommand(deviceId()))
{

}

bool LogicalMuxer::value(int channelCode) const
{
    switch (channelCode) {
    case LMCommand::Zero:      return false;
    case LMCommand::One:       return true;
    case LMCommand::InvCO3:    return !m_CO3->value();
    case LMCommand::InvCO2:    return !m_CO2->value();
    case LMCommand::InvCO1:    return !m_CO1->value();
    case LMCommand::InvCO0:    return !m_CO0->value();
    case LMCommand::InvWRLFT:  return m_INV_WRLFT->value();
    case LMCommand::InvWRRT:   return m_INV_WRRT->value();
    case LMCommand::InvXWRLFT: return m_INV_XWRLFT->value();
    case LMCommand::InvXWRRT:  return m_INV_XWRRT->value();
    case LMCommand::InvXWR0:   return !m_XWR0->value();
    case LMCommand::InvXWR3:   return !m_XWR3->value();
    case LMCommand::InvA15:    return !m_A15->value();
    case LMCommand::InvB15:    return !m_B15->value();
    case LMCommand::InvDT:     return !m_DT->value();
    case LMCommand::InvDR:     return !m_DR->value();
    default:                   return false;
    }
}

void LogicalMuxer::execute()
{
    std::uint64_t opcode = m_MI->value();
    int m0 = (opcode >> 5) & 0x1F;
    int m1 = (opcode) & 0x1F;

    m_M0->setValue(value(m0));
    m_M1->setValue(value(m1));
}
