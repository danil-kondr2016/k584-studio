#include "externalsystem.h"

using ObjectID::Device_External;

ExternalSystem::ExternalSystem()
: Device(ObjectID::Create(Device_External, ObjectID::Type::Device, 0))
, m_Ready(new SinglePin("ГТ"))
, m_TX(new SinglePin("ПД"))
, m_DRA(new SinglePin("ППД"))
, m_DTA(new SinglePin("ППД"))
, m_DS(new SinglePin("СД"))
, m_Data(new PinGroup("МВн", 16))
, m_ReadyDecoder(new BooleanCommandDecoder(ObjectID::Device_External_Ready_Decoder, "ГТ"))
, m_TXDecoder(new BooleanCommandDecoder(ObjectID::Device_External_TX_Decoder, "ПД"))
, m_DRADecoder(new BooleanCommandDecoder(ObjectID::Device_External_DRA_Decoder, "ППД"))
{
}

void ExternalSystem::setData(unsigned data) {
    // Если данные пришли с внешней системы на ЭВМ,
    // ставим сигнал СД
    if (m_WantsInput) {
        m_DS->setValue(true);
        m_Data->setValue(data);
    }

    // Если данные переданы на внешнюю систему с ЭВМ,
    // ставим сигнал ППД
    if (m_TX->value()) {
        m_DTA->setValue(true);
        m_Data->setValue(data);
        hasOutput.emit(data);
    }
}

bool ExternalSystem::execute()
{
    // Обнаружение фронта и среза
    m_ReadyPrev = m_ReadyCurrent;
    m_ReadyCurrent = m_Ready->value();

    // Выдача данных на ЭВМ по срезу сигнала ГТ
    if (!m_WantsInput) {
        m_WantsInput = m_ReadyPrev && !m_ReadyCurrent;
        if (m_WantsInput) {
            m_DS->reset();
            m_Data->reset();
        }
    }

    if (m_WantsInput) {
        // Если данные приняты, и машина это подтверждает,
        // то сигнал СД снимается вместе с данными
        if (m_DS->value() && m_DRA->value()) {
            m_DS->reset();
            m_Data->reset();
            m_WantsInput = false;
        }
    }

    // Если данные переданы, машина их подтвердила и сняла
    // сигнал ПД, то система снимает данные
    if (!m_TX->value()) {
        m_DTA->reset();
        m_Data->reset();
    }

    return true;
}
