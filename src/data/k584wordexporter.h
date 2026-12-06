/*
 * Copyright (c) 2026 Danila A. Kondratenko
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

#ifndef K584WORDEXPORTER_H
#define K584WORDEXPORTER_H

#include "devices/readonlymemory.h"
#include "devices/fullmicrocodeworddecoder.h"

#include <filesystem>

/** \addtogroup data
 * @{
 */

/**
 * \brief Класс-преобразователь микрокода в файл DOCX.
 */
class K584WordExporter
{
private:
    /// Сокращение для ObjectID::ObjectID.
    using ObjID = ObjectID::ObjectID;

    /**
     * \brief ПЗУ, с которым работает преобразователь.
     */
    ReadOnlyMemory *m_ROM;

    /**
     * \brief Декодер микрокоманд, с которым будет работать преобразователь.
     */
    FullMicrocodeWordDecoder *m_Decoder;

public:
    /**
     * Конструктор преобразователя.
     *
     * \param rom ПЗУ
     * \param decoder декодер команд
     */
    K584WordExporter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder);

    /**
     * \brief Экспортировать содержимое ПЗУ в файл DOCX.
     * \param outputPath путь к документу
     * \return true, если удалось сохранить файл DOCX, false, если нет
     */
    bool saveInto(const std::filesystem::path &outputPath, const std::string &fileTitle);
};

/** @} */

#endif // K584WORDEXPORTER_H
