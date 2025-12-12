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

#ifndef INVALIDFORMATERROR_H
#define INVALIDFORMATERROR_H

#include <stdexcept>
#include <string>

/** \addtogroup data
 * @{
 */

/**
 * \brief Исключение "Неверный формат файла".
 */
class InvalidFormatError : public std::runtime_error
{
public:
    /**
     * Конструктор исключения.
     * \param what текст исключения
     */
    explicit InvalidFormatError(const std::string &what) : std::runtime_error(what)
    {}

    /**
     * Конструктор исключения.
     * \param what текст исключения
     */
    explicit InvalidFormatError(const char *what) : std::runtime_error(what)
    {}
};

/** @} */

#endif // INVALIDFORMATERROR_H
