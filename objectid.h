#ifndef OBJECTID_H
#define OBJECTID_H

#include <cstdint>

namespace ObjectID {

enum class ObjectID : std::uint32_t {};

const ObjectID NullObject = ObjectID(0);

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

static inline ObjectID Create(int device, Type type, int subDevice)
{
    return static_cast<ObjectID>(((device & 0xFFFF) << 16)
    | ((static_cast<int>(type) & 0xF) << 12)
        | (subDevice & 0xFFF));
}

static inline int GetDevice(ObjectID objectId)
{
    return (static_cast<std::uint32_t>(objectId) >> 16) & 0xFFFF;
}

static inline Type GetObjectType(ObjectID objectId)
{
    return static_cast<Type>((static_cast<std::uint32_t>(objectId) >> 12) & 0xF);
}

static inline int GetSubdevice(ObjectID objectId)
{
    return (static_cast<std::uint32_t>(objectId) & 0xFFF);
}

};

#endif // OBJECTID_H
