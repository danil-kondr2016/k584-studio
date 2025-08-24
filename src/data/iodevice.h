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
