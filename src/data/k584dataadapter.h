/*
 * Copyright (c) 2025, 2026 Danila A. Kondratenko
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

#ifndef K584DATAADAPTER_H
#define K584DATAADAPTER_H

#include "devices/readonlymemory.h"
#include "devices/fullmicrocodeworddecoder.h"

#include <cbor.h>

#include <filesystem>
#include <iostream>
#include <map>

/** \defgroup data Импорт и экспорт данных
 *
 * Программа K584 Studio получает данные из внешней среды и
 * отдаёт данные в виде файлов и элементов буфера обмена. Для хранения
 * кода используется файл в формате K584, который содержит объект
 * CBOR и описывается соответствующей схемой CDDL (см. K584DataAdapter).
 * @{
 */

/**
 * \brief Класс-адаптер для импорта и экспорта файлов в формате K584.
 *
 * Файлы K584 являются объектами CBOR и описываются схемой CDDL:
 * \code
 * ; CDDL scheme for K584 file format
 * FILE = #6.55799(k584-data)
 *
 * ta-uint64le = #6.71(bstr)
 * address = 0..1023
 * k584-data = [k584-header, * any, k584-packing, * any, k584-code, * any]
 * k584-header = #6.7725142533564883300({version: uint .ge 1})   ; 'k584head' tag
 * k584-packing = #6.7725142533497774880({uint => [uint, uint]}) ; 'k584dec ' tag
 * k584-code = #6.7725142533481653349({                          ; 'k584code' tag
 *   code: (ta-uint64le / bytes) .size 0..8192,
 *   ? comments: {* address => text},
 *   ? breakpoints: [* address]
 * })
 * \endcode
 */
class K584DataAdapter
{
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;
    /**
     * \brief Описатель упаковки команды для устройства в одно кодовое 
     * слово.
     *
     * \todo объединить с FullMicrocodeWordDecoder::PackingDescriptor
     * в одну структуру
     * \see FullMicrocodeWordDecoder::PackingDescriptor
     */
    struct PackingDescriptor {
        CodeWord mask; ///< маска поля кодового слова
        int shift; ///< смещение поля кодового слова
    };

    /**
     * \brief ПЗУ, с которым работает адаптер.
     */
    ReadOnlyMemory *m_ROM;
    
    /**
     * \brief Декодер микрокоманд, с которым будет работать адаптер.
     */
    FullMicrocodeWordDecoder *m_Decoder;
    
    /**
     * \brief Версия формата.
     */
    uint64_t m_version;
    
    /**
     * \brief Описатели упаковки команд для каждого из устройств.
     */
    std::map<ObjID, PackingDescriptor> m_packingDescriptors;

    /**
     * \brief Загрузить все секции файла из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadAllSections(cbor_item_t *item);

    /**
     * \brief Загрузить заголовок из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadHeader(cbor_item_t *item);
    /**
     * \brief Загрузить описатели упаковки команд из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadPackingDescriptors(cbor_item_t *item);
    /**
     * \brief Загрузить секцию с кодом из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadCodeSection(cbor_item_t *item);

    /**
     * \brief Загрузить микрокод из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadMicrocode(cbor_item_t *item);
    /**
     * \brief Загрузить комментарии из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadComments(cbor_item_t *item);
    /**
     * \brief Загрузить точки останова из элемента CBOR.
     *
     * \param item элемент CBOR
     */
    void loadBreakpoints(cbor_item_t *item);

    /**
     * \brief Записать заголовок в файл.
     *
     * \param output файл или устройство
     */
    void saveHeader(std::ostream &output);
    /**
     * \brief Записать описатели упаковки команд в файл.
     *
     * \param output файл или устройство
     */
    void savePackingDescriptors(std::ostream &output);
    /**
     * \brief Записать секцию с кодом в файл.
     *
     * \param output файл или устройство
     */
    void saveCodeSection(std::ostream &output);

    /**
     * \brief Записать микрокод в файл.
     *
     * \param output файл или устройство
     */
    void saveMicrocode(std::ostream &output);
    /**
     * \brief Записать комментарии в файл.
     *
     * \param output файл или устройство
     */
    void saveComments(std::ostream &output);
    /**
     * \brief Записать точки останова в файл.
     *
     * \param output файл или устройство
     */
    void saveBreakpoints(std::ostream &output);

public:
    /**
     * Конструктор адаптера.
     *
     * \param rom ПЗУ
     * \param decoder декодер команд
     */
    K584DataAdapter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder);

    /**
     * \brief Загрузить файл в формате K584 в ПЗУ.
     * 
     * При загрузке файла в формате K584 из него будут извлечены
     * все микроинструкции, все комментарии и все сохранённые точки
     * останова.
     *
     * \todo при отделении библиотеки из состава K584 Studio никаких 
     * исключений не выбрасывать за бинарную границу
     *
     * \param inputPath путь к файлу
     * \throw InvalidFormatError если формат файла неверный
     * \throw TooBigFileError если размер файла превышает 100 МБ
     */
    void loadData(const std::filesystem::path &inputPath);
    /**
     * \brief Сохранить содержимое ПЗУ в файл.
     *
     * \param outputPath путь к файлу
     */
    void saveData(const std::filesystem::path &outputPath);
};

/** @} */

#endif // K584DATAADAPTER_H
