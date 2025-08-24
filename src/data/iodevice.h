#ifndef IODEVICE_H
#define IODEVICE_H

#include <QIODevice>
#include <QDebug>

#include <vector>

/**
 * Abstraction for IO devices
 */
class IODevice
{
    QIODevice *m_ioDevice;

public:
    IODevice(QIODevice *device)
    : m_ioDevice(device)
    {
    }

    bool isSequential() const
    {
        return m_ioDevice->isSequential();
    }

    int64_t size() const
    {
    	return m_ioDevice->size();
    }

    int64_t read(char *data, int64_t maxSize)
    {
    	return m_ioDevice->read(data, maxSize);
    }

    std::vector<uint8_t> read(int64_t maxSize)
    {
	std::vector<uint8_t> result(maxSize);

	auto x = read(reinterpret_cast<char *>(result.data()), maxSize);
	result.resize(x);
	qDebug() << x;

	return result;
    }

    std::vector<uint8_t> readAll()
    {
	return read(size());
    }

    int64_t write(const char *data, int64_t size)
    {
    	return m_ioDevice->write(data, size);
    }
};

#endif // IODEVICE_H
