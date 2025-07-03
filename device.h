#ifndef DEVICE_H
#define DEVICE_H

#include <string>
#include <vector>
#include <memory>
#include <cstdint>

#include "namedvalue.h"
#include "singlepin.h"
#include "register.h"
#include "commanddecoder.h"
#include "objectid.h"

class Device
{
private:
    using ObjID = ObjectID::ObjectID;
    ObjID m_objectId;
public:
    Device(ObjID objectId) : m_objectId(objectId)
    {}

    ObjID objectId() const {
        return m_objectId;
    }

    virtual std::string name() const = 0;
    virtual std::vector<std::shared_ptr<SinglePin>> inputs() const = 0;
    virtual std::vector<std::shared_ptr<SinglePin>> outputs() const = 0;
    virtual std::vector<std::shared_ptr<Register>> registers() const = 0;

    virtual std::shared_ptr<CommandDecoder> command() const = 0;

    virtual std::vector<std::shared_ptr<NamedValue>> deviceState() const = 0;
    virtual std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const = 0;
    virtual std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const = 0;

    virtual bool execute() = 0;
    virtual void reset() = 0;
};

#endif // DEVICE_H
