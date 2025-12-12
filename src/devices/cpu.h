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

#ifndef CPU_H
#define CPU_H

#include "singlepin.h"
#include "device.h"
#include "commanddecoder.h"
#include "cpucommand.h"

#include "objectid.h"

/** \addtogroup devices
 * @{
 */

namespace ObjectID {
const int Device_CPU = 1;
}

/**
 * \brief Блок микропроцессоров.
 *
 * Блок микропроцессоров реализован на основе четырёх микропроцессорных
 * секций К584ВМ1 и схемы ускоренного переноса К1533ИП1, что образует
 * 16-битное арифметико-логическое устройство.
 *
 * Описание микросхемы К584ВМ1 дано в книге Хвоща С. Т. "Инжекционные
 * микропроцессоры в управлении промышленным оборудованием", а также
 * в справочнике Хвоща "Микропроцессоры и микроЭВМ в системах 
 * автоматического управления".
 *
 * \see CPUCommand
 */
class MicroprocessorUnit : public Device
{
private:
    /// Массив регистров общего назначения (РОН0-РОН7).
    std::array<std::shared_ptr<Register>, 8> m_registers;
    /// Рабочий регистр (РР).
    std::shared_ptr<Register> m_WR; 
    /// Расширенный рабочий регистр (РРР).
    std::shared_ptr<Register> m_XWR;
    
    /// Временное хранилище для значения РРР. 
    short m_bufXWR; 
    /// Временное хранилище для значения шины адреса. 
    short m_bufDA;

    /// Шина микроинструкций.
    std::shared_ptr<PinGroup> m_MI;
    /// Входной перенос (ВхПАЛУ).
    std::shared_ptr<SinglePin> m_CarryIn;

    /// Входной пин P0. Отвечает за позицию БМП.
    std::shared_ptr<SinglePin> m_P0; 
    /// Входной пин !ПСч (инверсный перенос счёта в РОН7).
    std::shared_ptr<SinglePin> m_INVPCI; 
    /// Входной пин ИНКР (счёт в РОН7).
    std::shared_ptr<SinglePin> m_INC; 
    /// Входной пин ПР (приоритет выдачи регистра РОН7).
    std::shared_ptr<SinglePin> m_PR;
    /// Входная шина БМП.
    std::shared_ptr<PinGroup> m_DI;

    /// Выходная шина БМП.
    std::shared_ptr<PinGroup> m_DO; 
    /**
     * \brief Шина адреса БМП.
     *
     * Выдача на шину происходит во втором полутакте, вследствие чего 
     * данные на ней становятся доступны только на следующей инструкции.
     */
    std::shared_ptr<PinGroup> m_DA; 

    /// Группа выходных флагов.
    std::shared_ptr<PinGroup> m_OutFlags;
    /// Флаг выходного переноса из старшей тетрады (ПАЛУ3).
    std::shared_ptr<SinglePin> m_CO3; 
    /// Флаг выходного переноса из третьей тетрады (ПАЛУ2).
    std::shared_ptr<SinglePin> m_CO2; 
    /// Флаг выходного переноса из второй тетрады (ПАЛУ1).
    std::shared_ptr<SinglePin> m_CO1; 
    /// Флаг выходного переноса из младшей тетрады (ПАЛУ0).
    std::shared_ptr<SinglePin> m_CO0;
    /// Инверсный флаг сдвига влево из РР (!СДЛ1).
    std::shared_ptr<SinglePin> m_INV_WRLFT;
    /// Инверсный флаг сдвига вправо из РР (!СДП1).
    std::shared_ptr<SinglePin> m_INV_WRRT;
    /// Инверсный флаг сдвига влево из РРР (!СДЛ2).
    std::shared_ptr<SinglePin> m_INV_XWRLFT;
    /// Инверсный флаг сдвига вправо из РРР (!СДП2).
    std::shared_ptr<SinglePin> m_INV_XWRRT;
    /// Младший разряд регистра РРР.
    std::shared_ptr<SinglePin> m_XWR0;
    /// Старший разряд регистра РРР.
    std::shared_ptr<SinglePin> m_XWR3;
    /// Старший бит шины A (аргумент 1) АЛУ БМП.
    std::shared_ptr<SinglePin> m_A15;
    /// Старший бит шины B (аргумент 2) АЛУ БМП.
    std::shared_ptr<SinglePin> m_B15;

    /// Декодер микрокоманды БМП.
    std::shared_ptr<CommandDecoder> m_CommandDecoder; 
    /// Декодер входного переноса БМП.
    std::shared_ptr<CommandDecoder> m_CarryInDecoder;

    /**
     * \brief Выполнить сложение с переносом.
     * 
     * \param var регистр-приёмник
     * \param arg1 регистр-источник 1 
     * \param arg2 регистр-источник 2
     * \param inverseArg1 инвертирование аргумента 1
     * \param inverseArg2 инвертирование аргумента 2 
     */
    void adc(CPUCommand::Nanoinstruction::Variable var,
             CPUCommand::Nanoinstruction::Argument arg1,
             CPUCommand::Nanoinstruction::Argument arg2,
             bool inverseArg1=false, bool inverseArg2=false);
             
    /**
     * \brief Выполнить побитовое И.
     * 
     * \param var регистр-приёмник
     * \param arg1 регистр-источник 1 
     * \param arg2 регистр-источник 2
     * \param inverseArg1 инвертирование аргумента 1
     * \param inverseArg2 инвертирование аргумента 2 
     */
    void logic_and(CPUCommand::Nanoinstruction::Variable var,
                   CPUCommand::Nanoinstruction::Argument arg1,
                   CPUCommand::Nanoinstruction::Argument arg2,
                   bool inverseArg1=false, bool inverseArg2=false);
                   
    /**
     * \brief Выполнить побитовое ИЛИ.
     * 
     * \param var регистр-приёмник
     * \param arg1 регистр-источник 1 
     * \param arg2 регистр-источник 2
     * \param inverseArg1 инвертирование аргумента 1
     * \param inverseArg2 инвертирование аргумента 2 
     */
    void logic_or(CPUCommand::Nanoinstruction::Variable var,
                  CPUCommand::Nanoinstruction::Argument arg1,
                  CPUCommand::Nanoinstruction::Argument arg2,
                  bool inverseArg1=false, bool inverseArg2=false);
                  
    /**
     * \brief Выполнить исключающее ИЛИ.
     * 
     * \param var регистр-приёмник
     * \param arg1 регистр-источник 1 
     * \param arg2 регистр-источник 2
     * \param inverseResult инвертирование результата
     */
    void logic_xor(CPUCommand::Nanoinstruction::Variable var,
                   CPUCommand::Nanoinstruction::Argument arg1,
                   CPUCommand::Nanoinstruction::Argument arg2,
                   bool inverseResult=false);

    /**
     * \brief Выполнить сдвиг на 1 бит.
     *
     * Сдвиг может быть применён либо к рабочему регистру РР
     * (CPUCommand::Nanoinstruction::Variable::WR), либо к
     * совокупности рабочего регистра РР и расширенного рабочего
     * регистра РРР (CPUCommand::Nanoinstruction::Variable::WR_XWR).
     * Направление и способ сдвига зависит от микроинструкции и
     * позиции микропроцессорной секции. При использовании сдвига
     * арифметического правого (CPUCommand::Nanoinstruction::Operation::ASR)
     * в рабочем регистре размножается старый знак РР, передаваемый через
     * аргумент old_sign.
     *
     * На рисунке ниже приведена работа инструкции сдвига для разных
     * операций и форматов команд. Форматы 4 и 6 соответствуют сдвигу
     * РР и РРР, формат 5 - сдвигу РР.
     * \image html shift.png
     *
     * \param op операция
     * \param var регистр
     * \param old_sign старый знак РР
     */
    void shift(CPUCommand::Nanoinstruction::Operation op,
               CPUCommand::Nanoinstruction::Variable var,
               bool old_sign=false);

    /**
     * \brief Получить значение аргумента.
     *
     * \param arg аргумент (регистр-источник).
     * \return значение регистра или шины.
     */
    BaseValue getArgument(CPUCommand::Nanoinstruction::Argument arg)
    {
        using ARG = CPUCommand::Nanoinstruction::Argument;
        switch(arg) {
        case ARG::NONE:
            return 0;
        case ARG::RF0: return m_registers[0]->value(); break;
        case ARG::RF1: return m_registers[1]->value(); break;
        case ARG::RF2: return m_registers[2]->value(); break;
        case ARG::RF3: return m_registers[3]->value(); break;
        case ARG::RF4: return m_registers[4]->value(); break;
        case ARG::RF5: return m_registers[5]->value(); break;
        case ARG::RF6: return m_registers[6]->value(); break;
        case ARG::RF7: return m_registers[7]->value(); break;
        case ARG::WR:  return m_WR->value(); break;
        case ARG::XWR: return m_XWR->value(); break;
        case ARG::DI:  return m_DI->value(); break;
        }

        return 0;
    }

    /**
     * \brief Записать значение в приёмник (регистр или шина).
     *
     * \param var переменная (приёмник, регистр или шина)
     * \param value значение
     */
    void setOutput(CPUCommand::Nanoinstruction::Variable var, BaseValue value)
    {
        using VAR = CPUCommand::Nanoinstruction::Variable;
        switch (var) {
        case VAR::RF0: m_registers[0]->setValue(value); break;
        case VAR::RF1: m_registers[1]->setValue(value); break;
        case VAR::RF2: m_registers[2]->setValue(value); break;
        case VAR::RF3: m_registers[3]->setValue(value); break;
        case VAR::RF4: m_registers[4]->setValue(value); break;
        case VAR::RF5: m_registers[5]->setValue(value); break;
        case VAR::RF6: m_registers[6]->setValue(value); break;
        case VAR::RF7: m_registers[7]->setValue(value); break;
        case VAR::WR:  m_WR->setValue(value); break;
        case VAR::XWR: m_XWR->setValue(value); break;
        case VAR::DO:  m_DO->setValue(value); break;
        default:;
        }
    }
public:
    /**
     * Конструктор БМП.
     */
    MicroprocessorUnit();

    virtual std::string name() const override
    {
        return "БМП";
    }

    virtual std::vector<std::shared_ptr<SinglePin>> inputs() const override
    {
        return {m_DI, m_P0, m_INVPCI, m_INC, m_PR};
    }

    virtual std::vector<std::shared_ptr<SinglePin>> outputs() const override
    {
        return {m_CO3, m_CO2, m_CO1, m_CO0,
                m_INV_WRLFT, m_INV_WRRT,
                m_INV_XWRLFT, m_INV_XWRRT,
                m_XWR0, m_XWR3, m_A15, m_B15,
                m_DO, m_DA};
    }

    virtual std::vector<std::shared_ptr<Register>> registers() const override
    {
        return {m_registers[0], m_registers[1], m_registers[2], m_registers[3],
                m_registers[4], m_registers[5], m_registers[6], m_registers[7],
                m_WR, m_XWR};
    }

    virtual std::vector<std::shared_ptr<NamedValue>> deviceState() const override
    {
        return {m_DI, m_DO, m_DA, m_MI,
                m_CarryIn, m_P0, m_INVPCI, m_INC, m_PR,
                m_CO3, m_CO2, m_CO1, m_CO0,
                m_INV_WRLFT, m_INV_WRRT,
                m_INV_XWRLFT, m_INV_XWRRT,
                m_XWR0, m_XWR3, m_A15, m_B15,
                m_registers[0], m_registers[1], m_registers[2], m_registers[3],
                m_registers[4], m_registers[5], m_registers[6], m_registers[7],
                m_WR, m_XWR};
    }

    virtual std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override
    {
        return {m_MI, m_CarryIn};
    }

    virtual std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override
    {
        return {m_CommandDecoder, m_CarryInDecoder};
    }

    virtual bool execute() override;
    virtual void reset() override
    {
        for (int i = 0; i < 8; i++) m_registers[i]->reset();
        m_WR->reset();
        m_XWR->reset();
        m_MI->reset();
        m_CarryIn->reset();
        m_P0->reset();
        m_INVPCI->reset();
        m_INC->reset();
        m_PR->reset();
        m_DI->reset();
        m_DO->reset();
        m_DA->reset();
        m_OutFlags->reset();
        m_bufXWR = m_bufDA = 0;
    }

    virtual std::shared_ptr<CommandDecoder> command() const override
    {
        return m_CommandDecoder;
    }

    /**
     * \brief Получить ссылку на декодер входного переноса.
     */
    std::shared_ptr<CommandDecoder> carryInputDecoder() const
    {
        return m_CarryInDecoder;
    }

    /**
     * \brief Получить ссылку на входную шину.
     */
    std::shared_ptr<PinGroup> input() const {
        return m_DI;
    }

    /**
     * \brief Получить ссылку на выходную шину.
     */
    std::shared_ptr<PinGroup> output() const {
        return m_DO;
    }

    /**
     * \brief Получить ссылку на шину микроинструкций.
     */
    std::shared_ptr<PinGroup> MI() const {
        return m_MI;
    }

    /**
     * \brief Получить ссылку на входной перенос..
     */
    std::shared_ptr<SinglePin> carryInput() const {
        return m_CarryIn;
    }
};

/** @} */

#endif // CPU_H
