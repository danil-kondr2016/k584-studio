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

#ifndef QTIODEVICE_H
#define QTIODEVICE_H

#include "iodevice.h"

#include <QIODevice>

/** \addtogroup data
 * @{
 */

/**
 * \brief Реализация интерфейса IODevice для Qt.
 *
 * \see IODevice
 */
class QtIODeviceImpl : public IODevice
{
    /// Устройство ввода-вывода Qt.
    QIODevice *m_ioDevice;

public:
    /**
     * Конструктор прокладки между Qt и IODevice.
     * \param device устройство ввода-вывода
     */
    QtIODeviceImpl(QIODevice *device)
    : m_ioDevice(device)
    {
    }

    bool isSequential() const override
    {
        return m_ioDevice->isSequential();
    }

    int64_t size() const override
    {
    	return m_ioDevice->size();
    }

    int64_t read(char *data, int64_t maxSize) override
    {
    	return m_ioDevice->read(data, maxSize);
    }

    std::vector<uint8_t> read(int64_t maxSize) override
    {
        std::vector<uint8_t> result(maxSize);

        auto x = read(reinterpret_cast<char *>(result.data()), maxSize);
        result.resize(x);

        return result;
    }

    std::vector<uint8_t> readAll() override
    {
	return read(size());
    }

    int64_t write(const char *data, int64_t size) override
    {
    	return m_ioDevice->write(data, size);
    }
};

/** @} */

#endif // QTIODEVICE_H
