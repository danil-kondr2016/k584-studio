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

#ifndef COMPUTER_H
#define COMPUTER_H

#include "cpu.h"
#include "mpc.h"
#include "lm.h"
#include "bt.h"
#include "externalsystem.h"

#include "namedvalue.h"
#include "singlepin.h"

#include "readonlymemory.h"
#include "fullmicrocodeworddecoder.h"

#include <memory>
#include <optional>

/** \addtogroup devices
 * @{
 */

/**
 * \brief МикроЭВМ.
 *
 * Состоит из блока микропроцессоров, блока микропрограммного управления,
 * мультиплексора логических условий и блока магистральных приёмопередатчиков.
 * Также микроЭВМ имеет связь с внешней системой.
 */
class Computer
{
public:
    /**
     * \brief Результат выполнения.
     */
    enum class ExecutionResult {
        Success, ///< успех
        RequireInput, ///< требование ввода
        InvalidInstruction ///< неверная инструкция
    };

private:
    /// Входное значение с внешней системы.
    std::optional<BaseValue> m_inputValue;
    /// Блок микропроцессоров (БМП).
    std::shared_ptr<MicroprocessorUnit> m_CPU;
    /// Блок микропрограммного управления (БМУ).
    std::shared_ptr<MicroprogramController> m_MPC;
    /// Мультиплексор логических условий (МЛУ).
    std::shared_ptr<LogicalMuxer> m_LM;
    /// Блок магистральных приёмопередатчиков (БМПП).
    std::shared_ptr<BusTransceiver> m_BT;
    /// Связь с внешней системой.
    std::shared_ptr<ExternalSystem> m_ES;

    /**
     * \brief Входная шина. 
     * К ней подключена шина М1 БМПП, входная шина БМП и 
     * шина данных БМУ.
     */
    std::shared_ptr<PinGroup> m_Input;
    /**
     * \brief Выходная шина. 
     * К ней подключена шина данных М2 БМПП и выходная 
     * шина БМП.
     */
    std::shared_ptr<PinGroup> m_Output;
    /**
     * \brief Внешняя шина. Соединена с шиной М3 БМПП.
     */
    std::shared_ptr<PinGroup> m_External;
    /**
     * \brief Шина адреса. Соединена с шиной адреса БМУ.
     */
    std::shared_ptr<PinGroup> m_Address;
    
    /**
     * \brief Внутренняя шина управляющих сигналов. 
     *
     * Является частью выходной шины, на неё подаются сигналы:
     *
     * <table>
     * <tr><th>Обозначение сигнала</th><th>Бит</th></tr>
     * <tr><td>ГТ (готовность системы)</td><td>0b001</td></tr>
     * <tr><td>ПД (передача данных)</td><td>0b010</td></tr>
     * <tr><td>ППД (подтверждение приёма данных)</td><td>0b100</td></tr>
     * </table>
     */
    std::shared_ptr<PinGroup> m_Control;
    /**
     * \brief Внешняя шина управляющих сигналов. Является частью внешней шины.
     * \see m_Control
     */
    std::shared_ptr<PinGroup> m_ExternalCtl;
    
    /// Постоянное запоминающее устройство.
    std::unique_ptr<ReadOnlyMemory> m_ROM;
    /// Декодер полной микрокоманды.
    std::unique_ptr<FullMicrocodeWordDecoder> m_Decoder;

    /**
     * \brief Выполнить микрокоманду для БМПП.
     *
     * \param opcode опкод
     * \param outputEnable сигнал "Разрешение вывода"
     * \param takeInput не используется
     *
     * \todo убрать параметр takeInput
     */
    ExecutionResult executeBT(unsigned opcode, bool outputEnable, bool takeInput=true);
    
    /**
     * \brief Взять данные с шины данных БМУ.
     *
     * При определённом режиме работы шины данных (ШД7-0 := РКМ или 
     * ШД15-8 := РКМ) необходимо, чтобы данные были доступны для БМП.
     * Для этого на основе опкода генерируется команда вида
     * ШДx := РКМ, ПА [ША].
     *
     * \param opcode опкод
     */
    bool takeDataFromMPC(unsigned opcode);
    
    /**
     * \brief Выполнить команду БМУ.
     *
     * \param opcode опкод
     */
    ExecutionResult executeMPC(unsigned opcode);
    
    /**
     * \brief Выполнить команду БМП.
     *
     * \param opcode опкод
     * \param carry входной перенос
     */
    ExecutionResult executeCPU(unsigned opcode, bool carry);
    
    /**
     * \brief Выполнить команду МЛУ.
     *
     * \param opcode опкод
     */
    ExecutionResult executeLM(unsigned opcode);
    
    /**
     * \brief Обработать сигналы, поступившие на внешнюю систему.
     */
    ExecutionResult executeES();

public:
    /**
     * Конструктор компьютера.
     */
    Computer();
    
    /**
     * \brief Получить ссылку на объект блока микропроцессоров.
     */
    std::weak_ptr<MicroprocessorUnit> processor() const {
        return m_CPU;
    }

    /**
     * \brief Получить ссылку на объект блока микропрограммного управления.
     */
    std::weak_ptr<MicroprogramController> microprogramController() const {
        return m_MPC;
    }

    /**
     * \brief Получить ссылку на объект мультиплексора логических условий.
     */
    std::weak_ptr<LogicalMuxer> logicalMuxer() const {
        return m_LM;
    }

    /**
     * \brief Получить ссылку на объект блока магистральных приёмопередатчиков.
     */
    std::weak_ptr<BusTransceiver> busTransceiver() const {
        return m_BT;
    }

    /**
     * \brief Получить ссылку на объект связи с внешней системой.
     */
    std::weak_ptr<ExternalSystem> externalSystem() const {
        return m_ES;
    }

    /**
     * \brief Получить ссылку на входную шину.
     */
    std::weak_ptr<PinGroup> inputBus() const {
        return m_Input;
    }

    /**
     * \brief Получить ссылку на выходную шину.
     */
    std::weak_ptr<PinGroup> outputBus() const {
        return m_Output;
    }

    /**
     * \brief Получить ссылку на внешнюю шину.
     */
    std::weak_ptr<PinGroup> externalBus() const {
        return m_External;
    }

    /**
     * \brief Получить ссылку на шину адреса.
     */
    std::weak_ptr<PinGroup> addressBus() const {
        return m_Address;
    }

    /**
     * \brief Получить список значений состояния микроЭВМ.
     */
    std::vector<std::shared_ptr<NamedValue>> computerState() const {
        return {m_Input, m_Output, m_External, m_Address};
    }

    /**
     * \brief Получить ссылку на ПЗУ микроЭВМ.
     */
    ReadOnlyMemory *rom() const {
        return m_ROM.get();
    }
    
    /**
     * \brief Получить ссылку на декодер микрокоманд микроЭВМ.
     */
    FullMicrocodeWordDecoder *commandDecoder() const {
        return m_Decoder.get();
    }
    
    /**
     * \brief Получить текущий адрес.
     */
    int address() const {
        return m_Address->value();
    }

    /**
     * \brief Имеется ли значение на вводе.
     */
    bool hasInput() const {
        return m_inputValue.has_value();
    }

    /**
     * \brief Требуется ли значение для внешней системы.
     */
    bool wantsInput() const {
        return m_ES->givesData();
    }
    
    /**
     * \brief Выполнить текущую микроинструкцию.
     *
     * Выполнение текущей микроинструкции начинается с того, что состояние
     * шин данных обнуляется. На внешнюю шину подаётся значение
     * m_inputValue, если оно присутствует. Кроме того, на выходную шину
     * отправляются сигналы ГТ, ПД, ППД.
     *
     * После этого исполняется команда для БМПП. Это необходимо для
     * пересылки сигналов на внешнюю систему.
     *
     * После этого обрабатываются сигналы внешней системы. Если система
     * ожидает данные, выполнение инструкции прекращается.
     *
     * Далее, если блок микропрограммного управления выдаёт данные на
     * шину данных, эти данные забираются и далее снова исполняется
     * команда для БМПП.
     *
     * Далее исполняется команда для блока микропроцессоров, после этого
     * снова исполняется команда для БМПП. Это необходимо для того, чтобы
     * данные с выходной шины были переданы в нужном направлении.
     *
     * Далее исполняется команда мультиплексора логических условий.
     *
     * Далее исполняется команда блока микропрограммного управления. После
     * этого устанавливается адрес текущей инструкции.
     *
     * При выполнении микроинструкции для каждого устройства им передаются
     * все входные значения и опкоды микрокоманд, после успешного
     * выполнения все выходные значения передаются на другие устройства
     * и на шины компьютера.
     *
     * Если в процессе исполнения возникает ошибка, исполнение инструкции
     * прекращается.
     *
     * \todo сделать проверку перед выполнением инструкции на вероятный
     * запрос ввода
     *
     * \return результат выполнения:
     * \li ExecutionResult::Success, если инструкция выполнена успешно
     * \li ExecutionResult::RequireInput, если требуется ввод значения
     * \li ExecutionResult::InvalidInstruction, если неверная инструкция
     */
    ExecutionResult executeSingleInstruction();

public:
    /**
     * \brief Установить текущий адрес микроинструкции.
     *
     * \param newAddress новый адрес
     */
    void setAddress(int newAddress);
    
    /**
     * \brief Установить входное значение.
     *
     * \param inputValue значение
     */
    void setInput(int inputValue);
    
    /**
     * \brief Убрать входное значение.
     */
    void cancelInput();

    /**
     * \brief Сбросить состояние компьютера.
     */
    void resetComputer();
};

/** @} */

#endif // COMPUTER_H
