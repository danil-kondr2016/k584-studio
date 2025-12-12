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

#ifndef INPUTDIALOG_H
#define INPUTDIALOG_H

#include <QDialog>

/** \addtogroup ui
 * @{
 */

namespace Ui {
class InputDialog;
}

/**
 * \brief Диалоговое окно ввода значения.
 * 
 * Диалоговое окно выглядит, как показано на рисунке ниже.
 * \image html external_input.png
 *
 * Элементы окна:
 * 1. поле ввода двоичного значения
 * 2. поле ввода десятичного значения
 * 3. галочки, или поле ввода двоичного значения при помощи мыши
 */
class InputDialog : public QDialog
{
    Q_OBJECT
    /// Значение.
    quint16 m_value;
public:
    /**
     * Конструктор диалогового окна.
     * \param parent окно-родитель
     */
    explicit InputDialog(QWidget *parent = nullptr);
    /**
     * Деструктор.
     */
    ~InputDialog();

    /**
     * \brief Получить введённое значение.
     */
    quint16 value() const;

private:
    /**
     * Элементы графического интерфейса.
     */
    Ui::InputDialog *ui;

public Q_SLOTS:
    /**
     * \brief Изменить введённое значение.
     * \param newValue новое значение
     */
    void setValue(quint16 newValue);
    /**
     * \brief Обновить диалоговое окно после изменения поля ввода 
     * двоичного числа.
     *
     * \param newText новый текст
     */
    void updateAfterBinaryLineEdit(QString newText);
    /**
     * \brief Обновить диалоговое окно после изменения поля ввода 
     * десятичного числа.
     * \param newText новый текст
     */
    void updateAfterDecimalLineEdit(QString newText);
    /**
     * \brief Обновить диалоговое оконо после изменения состояния галочек.
     */
    void updateAfterChangingCheckboxes(bool);
    /**
     * \brief Обновить окно.
     */
    void updateVisual();
};

/** @} */

#endif // INPUTDIALOG_H
