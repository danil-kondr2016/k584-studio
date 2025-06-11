#ifndef SINGLEPIN_H
#define SINGLEPIN_H

#include <string>
#include <cstdint>
#include <vector>
#include <memory>
#include <exception>
#include <stdexcept>

#include <QObject>
#include <QDebug>

class PinGroup;

class SinglePin : public QObject
{
    Q_OBJECT

    std::string m_name;
    bool m_defaultValue : 1;
    bool m_value        : 1;
public:
    SinglePin(std::string name, bool defaultValue, bool value)
        : m_name(name), m_defaultValue(defaultValue), m_value(value)
    {}

    SinglePin(std::string name, bool defaultValue=false)
        : m_name(name), m_defaultValue(defaultValue), m_value(defaultValue)
    {}

    std::string name() const {
        return m_name;
    }

    virtual void reset() {
        m_value = m_defaultValue;
    }

    virtual std::uint64_t value() const {
        return m_value ? 1 : 0;
    }

    virtual int width() const {
        return 1;
    }

    virtual std::shared_ptr<SinglePin> addPin(std::string name, bool defaultValue, bool value) {
        throw std::runtime_error("you cannot add a pin to single pin");
    }
    virtual std::shared_ptr<PinGroup> addPins(std::string name, int width, std::uint64_t defaultValue, std::uint64_t value) {
        throw std::runtime_error("you cannot add a series of pins to single pin");
    }
    virtual std::shared_ptr<SinglePin> addPin(std::string name, bool defaultValue) {
        return addPin(name, defaultValue, defaultValue);
    }
    virtual std::shared_ptr<PinGroup> addPins(std::string name, int width, std::uint64_t defaultValue) {
        return addPins(name, width, defaultValue, defaultValue);
    }
public slots:
    virtual void setValue(std::uint64_t newValue) {
        m_value = newValue != 0;
        emit valueChanged(m_value ? 1 : 0);
    }
signals:
    void valueChanged(std::uint64_t newValue);
};

class PinGroup : public SinglePin
{
    Q_OBJECT

    std::vector<std::shared_ptr<SinglePin>> m_pins;
public:
    PinGroup(std::string name, int width, std::uint64_t defaultValue, std::uint64_t value)
        : SinglePin(name, false)
    {
        if (width < 1)
            return;

        for (int i = 0; i < width; i++) {
            std::uint64_t mask = (1 << width);
            addPin("", defaultValue&mask, value&mask);
        }
    }

    PinGroup(std::string name, int width=0, std::uint64_t defaultValue=0)
        : PinGroup(name, width, defaultValue, defaultValue)
    {

    }

    virtual void reset() override {
        for (std::shared_ptr<SinglePin> pin : m_pins)
            pin->reset();
    }

    virtual std::uint64_t value() const override {
        std::uint64_t result = 0;

        int lastWidth = 0;
        for (std::shared_ptr<SinglePin> pin : m_pins) {
            result <<= pin->width();
            result |= pin->value();
        }

        return result;
    }

    virtual int width() const override {
        int width = 0;

        for (std::shared_ptr<SinglePin> pin : m_pins) {
            width += pin->width();
        }

        return width;
    }

    virtual std::shared_ptr<SinglePin> addPin(std::string name, bool defaultValue, bool value) {
        if (width() + 1 > 64) {
            throw std::runtime_error("width of pin group should not exceed 64");
        }

        std::shared_ptr<SinglePin> pin(new SinglePin(name, defaultValue, value));
        m_pins.push_back(pin);
        return pin;
    }

    virtual std::shared_ptr<PinGroup> addPins(std::string name, int width, std::uint64_t defaultValue, std::uint64_t value) {
        if (this->width() + width > 64) {
            throw std::runtime_error("width of pin group should not exceed 64");
        }

        std::shared_ptr<PinGroup> pinGroup(new PinGroup(name));

        for (int i = 0; i < width; i++) {
            std::uint64_t mask = (1 << width);
            pinGroup->addPin("", defaultValue&mask, value&mask);
        }

        m_pins.push_back(pinGroup);
        return pinGroup;
    }
public slots:
    virtual void setValue(std::uint64_t newValue) {
        std::uint64_t mask = 0;

        for (auto iter = m_pins.rbegin(); iter != m_pins.rend(); iter++) {
            auto pin = *iter;
            mask = (1 << pin->width()) - 1;
            pin->setValue(newValue & mask);
            newValue >>= pin->width();
        }

        emit valueChanged(newValue);
    }
};

#endif // SINGLEPIN_H
