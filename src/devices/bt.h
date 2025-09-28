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

#ifndef BT_H
#define BT_H

#include "device.h"

#include "register.h"
#include "singlepin.h"
#include "commanddecoder.h"
#include "btcommand.h"

#include "objectid.h"

/** \addtogroup devices
 * @{
 */

namespace ObjectID {
const int Device_BT = 4;
const ObjectID Device_BT_OE_Decoder = Create(Device_BT, Type::CommandFieldDecoder, 1);
}

/**
 * \brief Блок магистрального приёмопередатчика.
 *
 * Реализован на базе трёх К584ВВ1: два К584ВВ1 отвечают за передачу
 * данных между шинами, один - за передачу управляющих сигналов от
 * микроЭВМ к внешней системе.
 *
 * Описание микросхемы К584ВВ1 дано в книге Хвоща С. Т. "Инжекционные
 * микропроцессоры в управлении промышленным оборудованием", а также
 * в справочнике Хвоща "Микропроцессоры и микроЭВМ в системах 
 * автоматического управления".
 *
 * \see BTCommand
 */
class BusTransceiver : public Device
{
private:
    /// Регистр РР1.
    std::shared_ptr<Register> m_R1;
    /// Регистр РР2.
    std::shared_ptr<Register> m_R2;
    
    /// Магистраль М1.
    std::shared_ptr<PinGroup> m_M1;
    /// Магистраль М2.
    std::shared_ptr<PinGroup> m_M2;
    /// Магистраль М3, соединяется с внешней системой.
    std::shared_ptr<PinGroup> m_M3;
    
    /**
     * \brief Магистраль М2 (старшие 8 бит, отвечает за управляющие 
     * сигналы от системы).
     */
    std::shared_ptr<PinGroup> m_M2X;
    
    /**
     * \brief Магистраль М3 (старшие 8 бит, отвечает за управляющие 
     * сигналы от системы).
     */
    std::shared_ptr<PinGroup> m_M3X;
    
    /// Шина микроинструкций.
    std::shared_ptr<PinGroup> m_MI;
    
    /**
     * \brief Сигнал "Разрешение вывода". 
     * \details При его установке осуществляется вывод
     * на магистраль М3.
     */
    std::shared_ptr<SinglePin> m_OE;

    /// Сигнал "Сопровождение данных".
    std::shared_ptr<SinglePin> m_DS;
    /// Сигнал "Подтверждение передачи данных".
    std::shared_ptr<SinglePin> m_DTA;

    /// Декодер для сигнала "Разрешение вывода".
    std::shared_ptr<CommandDecoder> m_OEDecoder;
    
    /// Декодер для микрокоманды БМПП.
    std::shared_ptr<CommandDecoder> m_CommandDecoder;

    /// Выполнить \a наноинструкцию.
    bool executeNanoinstruction(BTCommand::Nanoinstruction &instr);
public:
    /**
     * Конструктор БМПП.
     */
    BusTransceiver();

    std::string name() const override {
        return "БМПП";
    }

    std::vector<std::shared_ptr<SinglePin>> inputs() const override {
        return {m_M1, m_M2, m_M3, m_DTA};
    }

    std::vector<std::shared_ptr<SinglePin>> outputs() const override {
        return {m_M1, m_M2, m_M3, m_DS};
    }

    std::vector<std::shared_ptr<Register>> registers() const override {
        return {m_R1, m_R2};
    }

    std::shared_ptr<CommandDecoder> command() const override {
        return m_CommandDecoder;
    }

    std::vector<std::shared_ptr<NamedValue>> deviceState() const override {
        return {m_M1, m_M2, m_M3, m_MI, m_DS, m_DTA, m_R1, m_R2};
    }

    std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override {
        return {m_OE, m_MI};
    }

    std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override {
        return {m_OEDecoder, m_CommandDecoder};
    }

    bool execute() override;

    void reset() override {
        m_MI->reset();
        m_M1->reset();
        m_M2->reset();
        m_M3->reset();
        m_M2X->reset();
        m_M3X->reset();
        m_R1->reset();
        m_R2->reset();
        m_OE->reset();
        m_DS->reset();
        m_DTA->reset();
    }

    /**
     * \brief Получить доступ к магистрали М1.
     */
    std::shared_ptr<PinGroup> M1() const {
        return m_M1;
    }

    /**
     * \brief Получить доступ к магистрали М2.
     */
    std::shared_ptr<PinGroup> M2() const {
        return m_M2;
    }

    /**
     * \brief Получить доступ к магистрали М3.
     */
    std::shared_ptr<PinGroup> M3() const {
        return m_M3;
    }

    /**
     * \brief Получить доступ к старшим битам магистрали М2.
     */
    std::shared_ptr<PinGroup> M2X() const {
        return m_M2X;
    }

    /**
     * \brief Получить доступ к старшим битам магистрали М3.
     */
    std::shared_ptr<PinGroup> M3X() const {
        return m_M3X;
    }

    /**
     * \brief Получить доступ к шине микроинструкций.
     */
    std::shared_ptr<PinGroup> MI() const {
        return m_MI;
    }

    /**
     * \brief Получить доступ к сигналу "Разрешение вывода".
     */
    std::shared_ptr<SinglePin> outputEnable() const {
        return m_OE;
    }
 
    /**
     * \brief Получить доступ к сигналу "Сопровождение данных".
     * \note Сигнал СД передаётся с внешней системы.
     */
    std::shared_ptr<SinglePin> dataStrobe() const {
        return m_DS;
    }

    /**
     * \brief Получить доступ к сигналу "Подтверждение передачи данных".
     * \note Сигнал ППД2 передаётся с внешней системы.
     */
    std::shared_ptr<SinglePin> dataTransmissionAcknowledgement() const {
        return m_DTA;
    }
};

/** @} */

#endif // BT_H
