#ifndef EXTERNALSYSTEM_H
#define EXTERNALSYSTEM_H

#include "commanddecoder.h"
#include "device.h"
#include "singlepin.h"

#include <sigc++/signal.h>

/** \addtogroup devices
 * @{
 */

namespace ObjectID {
const int Device_External = 5;
const ObjectID Device_External_Ready_Decoder = Create(Device_External, Type::CommandFieldDecoder, 1);
const ObjectID Device_External_TX_Decoder = Create(Device_External, Type::CommandFieldDecoder, 2);
const ObjectID Device_External_DRA_Decoder = Create(Device_External, Type::CommandFieldDecoder, 3);
};


/**
 * \brief Внешняя система.
 *
 * Внешняя система отвечает за связь пользователя с микроЭВМ и
 * обменивается с микроЭВМ сигналами. Внешний интерфейс состоит из
 * параллельной двунаправленной 16-битной шины данных и пяти
 * сигналов, управляющих потоком данных между микроЭВМ и внешней
 * системой.
 *
 * Внешняя система принимает следующие сигналы:
 * \li сигнал "Готовность системы" или ГТ - передаётся микроЭВМ, когда
 * она запрашивает данные. Данные выдаются внешней системы по срезу
 * сигнала ГТ.
 * \li сигнал "Передача данных" или ПД - передаётся микроЭВМ, когда
 * она передаёт данные, вместе с данными. Обрабатывается внешней системой
 * как сигнал сопровождения данных и выставляет сигнал подтверждения передачи
 * данных (ППД2).
 * \li сигнал "Подтверждение приёма данных" или ППД1 (в микрокоде
 * обозначается как ППД) - передаётся микроЭВМ, когда она приняла данные
 * от внешней системы.
 *
 * Данные сигналы являются частью полной микрокоманды.
 *
 * Внешняя система передаёт следующие сигналы:
 * \li сигнал "Сопровождение данных" или СД - передаётся внешней
 * системой, когда она выдаёт данные на микроЭВМ. Сигнал передаётся и
 * снимается вместе с данными, снятие данных происходит по высокому
 * потенциалу сигнала ППД1.
 * \li сигнал "Подтверждение передачи данных" или ППД2 - передаётся
 * внешней системой, когда она приняла данные от микроЭВМ. Сигнал
 * снимается по низкому потенциалу ПД.
 *
 * \todo что-то сделать с наименованием сигналов - в системе два сигнала,
 * которые называются как ППД
 */
class ExternalSystem : public Device
{
private:
    /// \brief Предыдущее значение сигнала ГТ.
    ///
    bool m_ReadyPrev = false;
    /// \brief Текущее значение сигнала ГТ.
    ///
    bool m_ReadyCurrent = false;

    /// \brief Флаг намерения принять данные от пользователя.
    ///
    bool m_WantsInput = false;
    /// \brief Блокировка состояния сигнала ГТ.
    /// \todo является костылём, нужно научиться обходиться без него
    bool m_Lock = false;

    /// \brief Сигнал "Готовность системы" (ГТ)
    ///
    std::shared_ptr<SinglePin> m_Ready;
    /// \brief Сигнал "Передача данных" (ПД)
    ///
    std::shared_ptr<SinglePin> m_TX;
    /// \brief Сигнал "Подтверждение приёма данных" (ППД1)
    ///
    std::shared_ptr<SinglePin> m_DRA;
    /// \brief Сигнал "Подтверждение передачи данных" (ППД2)
    /// Выдаётся внешней системой и идёт на МЛУ.
    std::shared_ptr<SinglePin> m_DTA;
    /// \brief Сигнал "Сопровождение данных" (СД)
    /// Выдаётся внешней системой и идёт на МЛУ.
    std::shared_ptr<SinglePin> m_DS;

    /// \brief Декодер значения сигнала ГТ
    ///
    std::shared_ptr<BooleanCommandDecoder> m_ReadyDecoder;
    /// \brief Декодер значения сигнала ПД
    ///
    std::shared_ptr<BooleanCommandDecoder> m_TXDecoder;
    /// \brief Декодер значения сигнала ППД1 (ППД)
    ///
    std::shared_ptr<BooleanCommandDecoder> m_DRADecoder;

public:
    /**
     * Конструктор внешней системы.
     */
    ExternalSystem();

    std::string name() const override {
        return "Внешняя система";
    }

    std::vector<std::shared_ptr<SinglePin>> inputs() const override {
        return {m_Ready, m_TX, m_DRA};
    }

    std::vector<std::shared_ptr<SinglePin>> outputs() const override {
        return {m_DS, m_DTA};
    }

    std::vector<std::shared_ptr<Register>> registers() const override {
        return {};
    }

    std::shared_ptr<CommandDecoder> command() const override {
        return std::shared_ptr<CommandDecoder>();
    }

    std::vector<std::shared_ptr<NamedValue>> deviceState() const override {
        return {};
    }

    std::vector<std::shared_ptr<NamedValue>> microcodeInputs() const override {
        return {m_Ready, m_TX, m_DRA};
    }

    std::vector<std::shared_ptr<CommandDecoder>> microcodeDecoders() const override {
        return {m_ReadyDecoder, m_TXDecoder, m_DRADecoder};
    }

    bool execute() override;

    void reset() override {
        m_ReadyPrev = m_ReadyCurrent = false;
        m_Lock = false;
        m_WantsInput = false;
        m_Ready->reset();
        m_TX->reset();
        m_DRA->reset();
        m_DS->reset();
        m_DTA->reset();
    }

    /**
     * \brief Получить ссылку на пин сигнала "Готовность системы".
     */
    std::shared_ptr<SinglePin> ready() const {
        return m_Ready;
    }

    /**
     * \brief Получить ссылку на пин сигнала "Передача данных".
     */
    std::shared_ptr<SinglePin> dataTransmission() const {
        return m_TX;
    }

    /**
     * \brief Получить ссылку на пин сигнала "Подтверждение приёма данных".
     */
    std::shared_ptr<SinglePin> dataReceivingAcknowledgement() const {
        return m_DRA;
    }

    /**
     * \brief Получить ссылку на пин сигнала "Подтверждение передачи данных".
     */
    std::shared_ptr<SinglePin> dataTransmissionAcknowledgement() const {
        return m_DTA;
    }

    /**
     * \brief Получить ссылку на пин сигнала "Сопровождение данных".
     */
    std::shared_ptr<SinglePin> dataStrobe() const {
        return m_DS;
    }

    /**
     * \brief Требует ли внешняя система данные.
     */
    bool givesData() const {
        return m_WantsInput;
    }

    /**
     * \brief Обладает ли внешняя система данными для передачи.
     */
    bool hasInput() const {
        return m_DS->value();
    }

    /**
     * \brief Передаёт ли внешняя система данные на микроЭВМ.
     */
    bool takesData() const {
        return m_DTA->value();
    }

    /**
     * \brief Установить присутствие данных на внешней системе.
     */
    void setData();

    /**
     * \brief Снять данные с внешней системы.
     */
    void resetData() {
        m_DS->reset();
        m_DTA->reset();
    }

    /**
     * \brief Заблокировать отслеживание сигнала ГТ на одну инструкцию.
     * \todo является жёстким костылём, нужно как-то обойтись без него
     */
    void lockReady() {
        m_Lock = true;
    }

    /**
     * \brief Сигнал "Данные получены внешней системой"
     * \todo при разделении библиотеки нужно что-то с ним делать, его
     * нельзя пробрасывать через бинарную границу
     */
    sigc::signal<void()> hasOutput;
};

/** @} */

#endif
