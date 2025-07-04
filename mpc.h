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

#ifndef MPC_H
#define MPC_H

#include "device.h"
#include "namedvalue.h"
#include "register.h"
#include "singlepin.h"

namespace ObjectID {
const int Device_MPC = 2;
}

class MicroprogramController : public Device
{
private:
    std::shared_ptr<Register> m_RMA1, m_RMA2;
    std::shared_ptr<Register> m_RIL, m_RIH;
    std::shared_ptr<PinGroup> m_Data, m_DataL, m_DataH;
    std::shared_ptr<SinglePin> m_M0, m_M1;
    std::shared_ptr<PinGroup> m_Address;

    std::shared_ptr<PinGroup> m_MI;
    std::shared_ptr<CommandDecoder> m_CommandDecoder;

    bool m_useRMA2;
public:
    MicroprogramController();

    virtual std::string name() const override {
        return "БМУ";
    }

    virtual std::vector<std::shared_ptr<SinglePin>> inputs() const override {
        return {m_Data};
    }

    virtual std::vector<std::shared_ptr<SinglePin>> outputs() const override {
        return {m_Address, m_M0, m_M1};
    }

    virtual std::vector<std::shared_ptr<Register>> registers() const override {
        return {m_RMA1, m_RMA2, m_RIL, m_RIH};
    }

    virtual std::shared_ptr<CommandDecoder> command() const override {
        return m_CommandDecoder;
    }

    virtual std::vector<std::shared_ptr<NamedValue>> deviceState() const override {
        return {m_Data, m_Address, m_M0, m_M1, m_RMA1, m_RMA2, m_RIL, m_RIH};
    }

    virtual std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override {
        return {m_MI};
    }

    virtual std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override {
        return {m_CommandDecoder};
    }

    std::shared_ptr<PinGroup> addressBus() const {
        return m_Address;
    }

    std::shared_ptr<PinGroup> dataBus() const {
        return m_Data;
    }

    std::shared_ptr<SinglePin> M0() const {
        return m_M0;
    }

    std::shared_ptr<SinglePin> M1() const {
        return m_M1;
    }

    std::shared_ptr<SinglePin> MI() const {
        return m_MI;
    }

    std::shared_ptr<Register> currentRMA() const {
        return m_useRMA2 ? m_RMA2 : m_RMA1;
    }

    virtual bool execute() override;
    virtual void reset() override {
        m_RMA1->reset();
        m_RMA2->reset();
        m_RIL->reset();
        m_RIH->reset();
        m_Data->reset();
        m_M0->reset();
        m_M1->reset();
        m_Address->reset();
        m_MI->reset();

        m_useRMA2 = false;
    }
};

#endif // MPC_H
