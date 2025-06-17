#ifndef OBJECTID_H
#define OBJECTID_H

#include <cstdint>

namespace ObjectID {

const std::uint64_t NullObject = 0;

enum class Type
{
    Device,
    Bus,
    Input,
    Output,
    Register,
    CommandFieldDecoder,
    CommandInput
};

static inline std::uint64_t Create(int device, Type type, int subDevice)
{
    return ((device & 0xFFFF) << 16)
    | ((static_cast<int>(type) & 0xF) << 12)
        | (subDevice & 0xFFF);
}

static inline int GetDevice(std::uint64_t objectId)
{
    return (objectId >> 16) & 0xFFFF;
}

static inline Type GetObjectType(std::uint64_t objectId)
{
    return static_cast<Type>((objectId >> 12) & 0xF);
}

static inline int GetSubdevice(std::uint64_t objectId)
{
    return (objectId & 0xFFF);
}

};

#endif // OBJECTID_H
