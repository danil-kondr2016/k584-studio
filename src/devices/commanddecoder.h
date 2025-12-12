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

#ifndef COMMANDDECODER_H
#define COMMANDDECODER_H

#include <array>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>

#include "commandtree.h"
#include "objectid.h"

#include "codeword.h"

/** \defgroup commands Декодирование команд
 * 
 * Для декодирования команд из полного кодового слова применяются
 * объекты, которые совместно работают как для представления команды
 * пользователю, так и для подачи различных частей микрокоманды
 * к каждому из устройств компьютера.
 *
 * За декодирование полного кодового слова отвечает 
 * FullMicrocodeWordDecoder, который может содержать ссылки на
 * объекты типа CommandDecoder.
 * @{
 */

/**
 * \brief Декодер микрокоманд.
 */
class CommandDecoder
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
     * Конструктор декодера микрокоманд.
     * \warning Используется только при конструировании классов-наследников.
     *
     * \param objectId идентификатор устройства
     */
    CommandDecoder(ObjID objectId) : m_objectId(objectId)
    {}

    /**
     * \brief Тип поля микрокоманды.
     */
    enum class FieldType {
        Numeric, ///< числовое поле
        Boolean, ///< булево поле
        Mnemonic ///< мнемоническое поле
    };

    /**
     * \brief Получить идентификатор декодера микрокоманд.
     */
    ObjID objectId() const {
        return m_objectId;
    }

    /**
     * \brief Получить ширину микрокоманды.
     */
    virtual int width() const = 0;

    /**
     * \brief Получить количество полей микрокоманды.
     */
    virtual int fieldCount() const = 0;
    
    /**
     * \brief Получить название поля микрокоманды.
     *
     * \param index номер поля
     * \return название поля
     */
    virtual std::string fieldName(int index) const = 0;
    
    /**
     * \brief Получить тип поля микрокоманды.
     *
     * \param index номер поля
     * \return тип поля
     */
    virtual FieldType fieldType(int index) const = 0;
    
    /**
     * \brief Получить номер главного поля микрокоманды.
     */
    virtual int mainField() const = 0;

    /**
     * \brief Тип представления значения поля микрокоманды.
     */
    enum class RepresentationType {
        Default, ///< по умолчанию
        Decimal, ///< десятичное представление
        Binary,  ///< двочиное представление
        Hexadecimal, ///< шестнадцатеричное представление
        Mnemonic ///< мнемоническое представление
    };

    /**
     * \brief Представить значение поля микрокоманды в виде строки.
     *
     * \todo реализовать возможность настройки представления полей
     *
     * \param index номер поля микрокоманды
     * \param value значение поля микрокоманды
     * \param type тип представления поля микрокоманды
     * \return представление значения в кодировке UTF-8.
     */
    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type=RepresentationType::Default) const = 0;
    
    /**
     * \brief Упаковать значения полей микрокоманды в микрокоманду.
     *
     * \param fieldValues значения полей
     * \return микрокоманда для устройства
     */
    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const = 0;
    
    /**
     * \brief Значение микрокоманды по умолчанию.
     */
    virtual CodeWord defaultValue() const = 0;

    /**
     * \brief Распаковать значение микрокоманды.
     *
     * \param value значение микрокоманды
     * \return массив значения полей микрокоманды
     */
    virtual std::vector<CodeWord> fieldValues(CodeWord value) const = 0;
    
    /**
     * \brief Получить дерево микрокоманд.
     */
    virtual std::shared_ptr<CommandTree> commandTree() const = 0;

    /**
     * Виртуальный деструктор по умолчанию.
     */
    virtual ~CommandDecoder() = default;
};

/**
 * \brief Декодер булевого значения.
 */
class BooleanCommandDecoder : public CommandDecoder
{
private:
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
    
    /**
     * Название булевого значения.
     */
    std::string m_name;
public:
    /**
     * \brief Конструктор декодера булевого значения.
     * 
     * \param deviceId идентификатор декодера
     * \param name название декодера
     */
    BooleanCommandDecoder(ObjID deviceId, std::string name="")
        : CommandDecoder(deviceId), m_name(name)
    {}

    virtual int width() const override {return 1;}

    virtual int fieldCount() const override {return 1;}

    virtual std::string fieldName(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return m_name;
    }

    virtual FieldType fieldType(int index) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        return FieldType::Boolean;
    };

    virtual int mainField() const override {return 0;}

    virtual std::string fieldRepresentation(int index, CodeWord value, RepresentationType type) const override {
        if (index > 1 || index < 0)
            throw std::out_of_range("field index out of bounds");

        switch (type) {
        case RepresentationType::Default:
        case RepresentationType::Mnemonic:
            return std::to_string(value != 0);
        default:
            return std::to_string((value != 0) ? 1 : 0);
        }
    }

    virtual CodeWord value(const std::vector<CodeWord> &fieldValues) const override {
        return fieldValues[0]&1;
    }

    virtual CodeWord defaultValue() const override {
        return false;
    };

    virtual std::vector<CodeWord> fieldValues(CodeWord value) const override {
        return {value&1};
    };
    virtual std::shared_ptr<CommandTree> commandTree() const override {
        return std::shared_ptr<CommandTree>(nullptr);
    }
};

/** @} */

#endif // COMMANDDECODER_H
