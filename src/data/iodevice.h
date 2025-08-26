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

#ifndef IODEVICE_H
#define IODEVICE_H

#include <cstdint>
#include <vector>

/**
 * Abstraction for IO devices
 */
class IODevice
{
public:
    virtual bool isSequential() const = 0;
    virtual int64_t size() const = 0;
    virtual int64_t read(char *data, int64_t maxSize) = 0;
    virtual std::vector<uint8_t> read(int64_t maxSize) = 0;
    virtual std::vector<uint8_t> readAll() = 0;
    virtual int64_t write(const char *data, int64_t size) = 0;
    virtual ~IODevice() = default;
};

#endif // IODEVICE_H
