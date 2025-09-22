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

#ifndef DEVICE_H
#define DEVICE_H

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

#include "namedvalue.h"
#include "singlepin.h"
#include "register.h"
#include "commanddecoder.h"
#include "objectid.h"

/** \defgroup devices Устройства
 *
 * Программа K584 Studio эмулирует микроЭВМ, которая состоит из
 * различных устройств и шин. Каждое устройство эмулируется независимо
 * друг от друга, внутри микроЭВМ они соединяются и работают совместно
 * для исполнения программного кода.
 *
 * МикроЭВМ состоит из следующих устройств:
 * - блока микропроцессоров (см. MicroprocessorUnit) на основе четырёх
 *   К584ВМ1 и схемы ускоренного переноса К1533ИП3;
 * - блока микропрограммного управления (см. MicroprogramController)
 *   на основе К584ВУ1;
 * - мультиплексора логических условий (см. LogicalMuxer);
 * - блока магистральных приёмопередатчиков (см. BusTransceiver) на
 *   основе трёх К584ВВ1.
 *
 * Кроме того, микроЭВМ связана с внешней системой (см. ExternalSystem),
 * которая обменивается данными с применением управляющих сигналов.
 * @{
 */

/**
 * \brief Абстрактный класс, описывающий устройство микроЭВМ.
 */
class Device
{
private:
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
    /**
     * \brief Идентификатор объекта.
     */
    ObjID m_objectId;
public:
    /**
     * Конструктор устройства.
     * 
     * \warning Используется только при конструировании классов-наследников.
     * При наследовании необходимо указывать идентификатор устройства 
     * \p objectId, который для каждого из типа устройств является постоянным.
     *
     * \param objectId идентификатор устройства
     */
    Device(ObjID objectId) : m_objectId(objectId)
    {}

    /**
     * \brief Получить идентификатор устройства.
     */
    ObjID objectId() const {
        return m_objectId;
    }

    /**
     * \brief Получить название устройства в кодировке UTF-8.
     */
    virtual std::string name() const = 0;
    
    /**
     * \brief Получить список входов устройства.
     */
    virtual std::vector<std::shared_ptr<SinglePin>> inputs() const = 0;
    
    /**
     * \brief Получить список выходов устройства.
     */
    virtual std::vector<std::shared_ptr<SinglePin>> outputs() const = 0;
    
    /**
     * \brief Получить список регистров устройства.
     */
    virtual std::vector<std::shared_ptr<Register>> registers() const = 0;

    /**
     * \brief Получить команду устройства.
     */
    virtual std::shared_ptr<CommandDecoder> command() const = 0;

    /**
     * \brief Получить список значений, описывающих состояние устройства.
     */
    virtual std::vector<std::shared_ptr<NamedValue>> deviceState() const = 0;
    
    /**
     * \brief Получить список входов для микроинструкции устройства.
     */
    virtual std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const = 0;
    
    /**
     * \brief Получить список декодеров для микроинструкции устройства.
     */
    virtual std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const = 0;

    /**
     * \brief Выполнить текущую микроинструкцию.
     * \return true, если выполнение прошло успешно, false - если возникла ошибка
     */
    virtual bool execute() = 0;
    
    /**
     * \brief Восстановить состояние устройства.
     */
    virtual void reset() = 0;

    /**
     * Виртуальный деструктор по умолчанию.
     */
    virtual ~Device() = default;
};

/** @} */

#endif // DEVICE_H
