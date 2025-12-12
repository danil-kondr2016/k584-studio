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

#ifndef LM_H
#define LM_H

#include "device.h"
#include "singlepin.h"

/** \addtogroup devices
 * @{
 */

namespace ObjectID {
const int Device_LM = 3;
}

/**
 * \brief Мультиплексор логических условий.
 *
 * Мультиплексор логических условий принимает на вход 14 
 * сигналов от различных систем:
 *
 * <table>
 * <caption id="lm_inputs">Входы мультиплексора логических условий</caption>
 * <tr>
 * <th>Вход</th>
 * <th>Источник</th>
 * <th>Назначение</th>
 * </tr>
 * <tr><td>ПАЛУ3</td><td>БМП</td><td>Перенос из старшей тетрады</td></tr>
 * <tr><td>ПАЛУ2</td><td>БМП</td><td>Перенос из третьей тетрады</td></tr>
 * <tr><td>ПАЛУ1</td><td>БМП</td><td>Перенос из второй тетрады</td></tr>
 * <tr><td>ПАЛУ0</td><td>БМП</td><td>Перенос из младшей тетрады</td></tr>
 * <tr><td>!СДЛ1</td><td>БМП</td><td>Инверсный сдвиг влево из регистра РР</td></tr>
 * <tr><td>!СДП1</td><td>БМП</td><td>Инверсный сдвиг вправо из регистра РР</td></tr>
 * <tr><td>!СДЛ2</td><td>БМП</td><td>Инверсный сдвиг влево из регистра РРР</td></tr>
 * <tr><td>!СДП2</td><td>БМП</td><td>Инверсный сдвиг вправо из регистра РРР</td></tr>
 * <tr><td>РРР0</td><td>БМП</td><td>Младший бит РРР</td></tr>
 * <tr><td>РРР3</td><td>БМП</td><td>Старший бит РРР</td></tr>
 * <tr><td>A15</td><td>БМП</td><td>Старший бит шины A АЛУ</td></tr>
 * <tr><td>B15</td><td>БМП</td><td>Старший бит шины B АЛУ</td></tr>
 * <tr><td>СД</td><td>БМПП</td><td>Сигнал сопровождения данных</td></tr>
 * <tr><td>ППД2</td><td>БМПП</td><td>Сигнал подтверждения приёма данных</td></tr>
 * </table>
 *
 * МЛУ выдаёт два сигнала: М0 и М1, на которые коммутируются сигналы со входов
 * согласно переданной микроинструкции (см. LMCommand).
 *
 * \see LMCommand
 */
class LogicalMuxer : public Device
{
private:
    // Inputs
    std::shared_ptr<SinglePin> m_CO3; ///< ПАЛУ3
    std::shared_ptr<SinglePin> m_CO2; ///< ПАЛУ2
    std::shared_ptr<SinglePin> m_CO1; ///< ПАЛУ1
    std::shared_ptr<SinglePin> m_CO0; ///< ПАЛУ0
    std::shared_ptr<SinglePin> m_INV_WRLFT; ///< !СДЛ1
    std::shared_ptr<SinglePin> m_INV_WRRT; ///< !СДП1
    std::shared_ptr<SinglePin> m_INV_XWRLFT; ///< !СДЛ2
    std::shared_ptr<SinglePin> m_INV_XWRRT; ///< !СДП2
    std::shared_ptr<SinglePin> m_XWR0; ///< РРР0
    std::shared_ptr<SinglePin> m_XWR3; ///< РРР3
    std::shared_ptr<SinglePin> m_A15; ///< A15
    std::shared_ptr<SinglePin> m_B15; ///< B15
    std::shared_ptr<SinglePin> m_DT; ///< СД
    std::shared_ptr<SinglePin> m_DR; ///< ППД2

    // Outputs
    std::shared_ptr<SinglePin> m_M0; ///< М0
    std::shared_ptr<SinglePin> m_M1; ///< М1

    // Command
    std::shared_ptr<PinGroup> m_MI; ///< Шина микрокоманд.
    /// Декодер микрокоманды.
    std::shared_ptr<CommandDecoder> m_CommandDecoder;

    /**
     * \brief Получить значение на выходе МЛУ по коду этого значения.
     * \param channelCode код значения
     * \param[out] ok правильность значения
     * \return значение на выходе МЛУ
     */
    bool value(int channelCode, bool *ok=nullptr) const;
public:
    /// Конструктор мультиплексора логических условий.
    LogicalMuxer();

    std::string name() const override {
        return "МЛУ";
    }

    std::vector<std::shared_ptr<SinglePin>> inputs() const override {
        return {m_CO3, m_CO2, m_CO1, m_CO0,
                m_INV_WRLFT, m_INV_WRRT, m_INV_XWRLFT, m_INV_XWRRT,
                m_XWR0, m_XWR3, m_A15, m_B15, m_DT, m_DR};
    }

    std::vector<std::shared_ptr<SinglePin>> outputs() const override {
        return {m_M0, m_M1};
    }

    std::vector<std::shared_ptr<Register>> registers() const override {
        return {};
    }

    std::vector<std::shared_ptr<NamedValue>> deviceState() const override {
        return {m_MI, m_CO3, m_CO2, m_CO1, m_CO0,
                m_INV_WRLFT, m_INV_WRRT, m_INV_XWRLFT, m_INV_XWRRT,
                m_XWR0, m_XWR3, m_A15, m_B15, m_DT, m_DR, m_M0, m_M1};
    }

    std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override {
        return {m_MI};
    }

    std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override {
        return {m_CommandDecoder};
    }

    std::shared_ptr<CommandDecoder> command() const override {
        return m_CommandDecoder;
    }

    /**
     * \brief Получить ссылку на шину микрокоманд.
     */
    std::shared_ptr<SinglePin> MI() const {
        return m_MI;
    }

    /**
     * \brief Получить ссылку на выход M0.
     */
    std::shared_ptr<SinglePin> M0() const {
        return m_M0;
    }

    /**
     * \brief Получить ссылку на выход M1.
     */
    std::shared_ptr<SinglePin> M1() const {
        return m_M1;
    }

    bool execute() override;
    void reset() override {
        m_MI->reset();
        m_CO3->reset();
        m_CO2->reset();
        m_CO1->reset();
        m_CO0->reset();
        m_INV_WRLFT->reset();
        m_INV_WRRT->reset();
        m_INV_XWRLFT->reset();
        m_INV_XWRLFT->reset();
        m_INV_XWRRT->reset();
        m_XWR0->reset();
        m_XWR3->reset();
        m_A15->reset();
        m_B15->reset();
        m_DT->reset();
        m_DR->reset();
        m_M0->reset();
        m_M1->reset();
    }
};

/** @} */

#endif // LM_H
