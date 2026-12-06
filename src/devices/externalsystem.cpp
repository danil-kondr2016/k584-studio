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

#include "externalsystem.h"

using ObjectID::Device_External;

ExternalSystem::ExternalSystem()
: Device(ObjectID::Create(Device_External, ObjectID::Type::Device, 0))
, m_Ready(new SinglePin("ГТ"))
, m_TX(new SinglePin("ПД"))
, m_DRA(new SinglePin("ППД"))
, m_DTA(new SinglePin("ППД"))
, m_DS(new SinglePin("СД"))
, m_ReadyDecoder(new BooleanCommandDecoder(ObjectID::Device_External_Ready_Decoder, "ГТ"))
, m_TXDecoder(new BooleanCommandDecoder(ObjectID::Device_External_TX_Decoder, "ПД"))
, m_DRADecoder(new BooleanCommandDecoder(ObjectID::Device_External_DRA_Decoder, "ППД"))
{
}

void ExternalSystem::setData() {
    // Если данные пришли с внешней системы на ЭВМ,
    // ставим сигнал СД
    if (m_WantsInput) {
        m_DS->setValue(true);
    }

    // Если данные переданы на внешнюю систему с ЭВМ,
    // ставим сигнал ППД
    if (m_TX->value()) {
        m_DTA->setValue(true);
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
    }

    if (m_WantsInput) {
        // Если данные приняты, и машина это подтверждает,
        // то сигнал СД снимается вместе с данными
        if (m_DS->value() && m_DRA->value()) {
            m_DS->reset();
            m_WantsInput = false;
        }
    }

    // Если данные переданы, машина их подтвердила и сняла
    // сигнал ПД, то система снимает данные
    if (!m_TX->value()) {
        m_DTA->reset();
    }

    return true;
}
