#ifndef QTIODEVICE_H
#define QTIODEVICE_H

#include "iodevice.h"

#include <QIODevice>

/**
 * Abstraction for IO devices
 */
class QtIODeviceImpl : public IODevice
{
    QIODevice *m_ioDevice;

public:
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

#endif // QTIODEVICE_H
