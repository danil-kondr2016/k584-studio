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

#ifndef FULLMICROCODEWORDDECODER_H
#define FULLMICROCODEWORDDECODER_H

#include <vector>
#include <map>
#include <memory>

#include "commanddecoder.h"
#include "objectid.h"

#include "codeword.h"

/** \addtogroup commands
 * @{
 */

/**
 * \brief Декодер полного кодового слова.
 *
 * Декодер позволяет распаковывать кодовое слово и получать из него
 * команды для разных устройств компьютера, а также из команд для
 * разных устройств собирать полное кодовое слово.
 *
 * Полное кодовое слово состоит из \a полей, а поля могут включать
 * в себя один или несколько \a столбцов. Способ объединения значения
 * столбцов в значение одного поля кодового слова определяется
 * соответствующим декодером микрокоманды.
 *
 * Максимальная ширина кодового слова составляет 64 бита.
 */
class FullMicrocodeWordDecoder
{
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
    /**
     * \brief Описатель упаковки команды для устройства в одно кодовое слово.
     * \details Описатель состоит из маски и смещения. При упаковке
     * вначале к опкоду применяется маска, а затем - смещение на \c shift
     * бит влево, после чего полученный результат складывается с общим
     * кодовым словом. При распаковке вначале к общему кодовому слову
     * применяется смещение вправо на \c shift бит, а затем - маска.
     *
     * Описатель описывает одно поле кодового слова, за которое отвечает
     * соответствующий декодер.
     */
    struct PackingDescriptor {
        CodeWord mask; ///< битовая маска
        int shift;     ///< смещение
    };

    /// Позиции декодеров команд.
    std::map<ObjID, int> m_commandDecoderPositions;
    /// Идентификаторы декодеров команд.
    std::vector<ObjID> m_commandDecoderIds;
    /// Описатели упаковки микрокоманд.
    std::map<ObjID, PackingDescriptor> m_packingDescriptors;
    /// Декодеры микрокоманд.
    std::map<ObjID, std::shared_ptr<CommandDecoder>> m_deviceCommandDecoders;
public:
    /**
     * \brief Столбец (подполе) полного кодового слова.
     * \details Структура описывает столбец полного кодового слова,
     * который отвечает за поле микрокоманды. Способ объединения полей
     * микрокоманды для одного устройства определяется декодером.
     * \see CommandDecoder
     */
    struct Subfield {
        ObjID objectId; ///< идентификатор декодера микрокоманд
        int subfield;   ///< номер поля микрокоманды в декодере                
        CommandDecoder::FieldType type; ///< тип поля микрокоманды
    };

private:
    /// Столбцы полного кодового слова.
    std::vector<Subfield> m_subfields;
    /// Названия столбцов полного кодового слова.
    std::vector<std::string> m_subfieldTitles;
    
public:
    /**
     * \brief Получить ширину полного кодового слова.
     */
    int width() const {
        int result = 0;
        for (std::pair<ObjID, std::shared_ptr<CommandDecoder>> field: m_deviceCommandDecoders)
            result += field.second->width();
        
        return result;
    }
    
    /**
     * \brief Получить количество полей кодового слова.
     */
    int fieldCount() const {
        return m_deviceCommandDecoders.size();
    }

    /**
     * \brief Получить ссылку на декодер микрокоманды по идентификатору
     * декодера микрокоманд.
     *
     * \param objectId идентификатор декодера микрокоманд
     * \return ссылка на декодер
     */
    std::weak_ptr<CommandDecoder> field(ObjID objectId) const {
        return m_deviceCommandDecoders.at(objectId);
    }

    /**
     * \brief Получить ссылку на декодер микрокоманды по номеру
     * декодера микрокоманд.
     *
     * \param index номер декодера микрокоманд
     * \return ссылка на декодер
     */
    std::weak_ptr<CommandDecoder> fieldAt(int index) const {
        return m_deviceCommandDecoders.at(m_commandDecoderIds[index]);
    }
    
    /**
     * \brief Получить идентификатор декодера микрокоманды по его
     * номеру.
     *
     * \param index номер декодера микрокоманд
     * \return идентификатор декодера микрокоманд
     */
    ObjID fieldIdAt(int index) const {
        return m_commandDecoderIds[index];
    }

    /**
     * \brief Получить маску поля кодового слова по идентификатору
     * декодера микрокоманды.
     *
     * \param objectId идентификатор декодера микрокоманд
     * \return маска поля кодового слова
     */
    CodeWord fieldMask(ObjID objectId) const {
        return m_packingDescriptors.at(objectId).mask;
    }

    /**
     * \brief Получить смещение поля кодового слова по идентификатору
     * декодера микрокоманды.
     *
     * \param objectId идентификатор декодера микрокоманд
     * \return смещение поля кодового слова
     */
    int fieldShift(ObjID objectId) const {
        return m_packingDescriptors.at(objectId).shift;
    }

    /**
     * \brief Получить позицию поля кодового слова по идентификатору
     * декодера микрокоманды.
     *
     * \param objectId идентификатор декодера микрокоманд
     * \return позиция поля кодового слова
     */
    int objectIdPosition(ObjID objectId) const {
        return m_commandDecoderPositions.at(objectId);
    }

    /**
     * \brief Получить количество столбцов кодового слова.
     */
    int subfieldCount() const {
        return m_subfields.size();
    }

    /**
     * \brief Получить столбец кодового слова по номеру.
     *
     * \param index индекс столбца кодового слова
     * \return ссылка на столбец кодового слова
     * \see Subfield
     */
    const Subfield &subfieldAt(int index) const {
        return m_subfields.at(index);
    }

    /**
     * \brief Получить название столбца кодового слова по номеру.
     *
     * \param index индекс столбца кодового слова
     * \return название столбца кодового слова
     */
    std::string subfieldTitle(int index) const {
        return m_subfieldTitles[index];
    }

    /**
     * \brief Добавить поле кодового слова.
     * \note После добавления ширина полного кодового слова не должна
     * превышать 64 бит.
     * \param field декодер микрокоманды
     */
    void addField(std::shared_ptr<CommandDecoder> field) {
        if (width() + field->width() > CODEWORD_WIDTH)
            throw std::runtime_error("command word width will exceed 64 bits");
        
        int fieldWidth = field->width();
        for (std::pair<ObjID const, PackingDescriptor> &packing: m_packingDescriptors) {
            packing.second.shift += fieldWidth;
        }

        int count = m_deviceCommandDecoders.size();
        m_packingDescriptors[field->objectId()] = PackingDescriptor{
            (CodeWord(1) << fieldWidth) - 1, 0
        };
        m_commandDecoderPositions[field->objectId()] = count;
        m_commandDecoderIds.push_back(field->objectId());
        m_deviceCommandDecoders[field->objectId()] = field;

        for (int i = 0; i < field->fieldCount(); i++) {
            m_subfields.push_back(Subfield{field->objectId(), i, field->fieldType(i)});
            m_subfieldTitles.push_back(field->fieldName(i));
        }
    }

    /**
     * \brief Добавить несколько полей кодового слова.
     * \note После добавления ширина полного кодового слова не должна
     * превышать 64 бит.
     * \param fields декодеры микрокоманды
     */
    void addFields(std::vector<std::shared_ptr<CommandDecoder>> fields) {
        int totalWidth = width();
        for (std::shared_ptr<CommandDecoder> field : fields)
            totalWidth += field->width();

        if (totalWidth > CODEWORD_WIDTH)
            throw std::runtime_error("command word width will exceed 64 bits");

        for (std::shared_ptr<CommandDecoder> field : fields) {
            addField(field);
        }
    }
    
    /**
     * \brief Упаковать микрокоманды для разных устройств в одно
     * кодовое слово.
     * \param deviceCommandValues опкоды микрокоманд для различных декодеров
     * \return полное кодовое слово
     */
    CodeWord value(const std::map<ObjID, CodeWord> &deviceCommandValues) const
    {
        CodeWord result = 0;
        
        for (std::pair<ObjID, CodeWord> value : deviceCommandValues) {
            PackingDescriptor packing = m_packingDescriptors.at(value.first);
            result |= (value.second & packing.mask) << packing.shift;
        }
        
        return result;
    }
    
    /**
     * \brief Получить значение полного кодового слова по умолчанию.
     */
    CodeWord defaultValue() const
    {
        CodeWord result = 0;

        for (std::pair<ObjID, std::shared_ptr<CommandDecoder>> decoder : m_deviceCommandDecoders) {
            PackingDescriptor packing = m_packingDescriptors.at(decoder.first);
            result |= (decoder.second->defaultValue() & packing.mask) << packing.shift;
        }

        return result;
    }
    
    /**
     * \brief Распаковать полное кодовое слово.
     * \param codeword кодовое слово
     * \return опкоды микрокоманд для различных декодеров
     */
    std::map<ObjID, CodeWord> decodeValues(CodeWord codeword) const
    {
        std::map<ObjID, CodeWord> result;
        for (std::pair<ObjID, PackingDescriptor> packing : m_packingDescriptors) {
            result[packing.first] = (codeword >> packing.second.shift) & packing.second.mask;
        }
        
        return result;
    }
};

/** @} */

#endif // FULLMICROCODEWORDDECODER_H
