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

#include "inputdialog.h"
#include "ui_inputdialog.h"

InputDialog::InputDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::InputDialog)
{
    ui->setupUi(this);
}

InputDialog::~InputDialog()
{
    delete ui;
}

quint16 InputDialog::value() const
{
    return m_value;
}

void InputDialog::setValue(quint16 newValue)
{
    m_value = newValue;
    updateVisual();
}

void InputDialog::updateVisual()
{
    for (int i = 0; i < 16; i++) {
        QString name = QString("checkBox_%1").arg(i+1);

        QCheckBox *checkBox = findChild<QCheckBox *>(name);
        int bit = m_value & (1 << (15-i));
        checkBox->setChecked(bit);
    }

    QString newBinary = QString("%1 %2 %3 %4")
                            .arg((m_value >> 12) & 15, 4, 2, QChar('0'))
                            .arg((m_value >> 8)  & 15, 4, 2, QChar('0'))
                            .arg((m_value >> 4)  & 15, 4, 2, QChar('0'))
                            .arg(m_value         & 15, 4, 2, QChar('0'));

    int cursorPos = ui->binaryLineEdit->cursorPosition();
    ui->binaryLineEdit->setText(newBinary);
    ui->binaryLineEdit->setCursorPosition(cursorPos);

    cursorPos = ui->decimalLineEdit->cursorPosition();
    ui->decimalLineEdit->setText(QString("%1").arg(m_value, 5, 10, QChar('0')));
    ui->decimalLineEdit->setCursorPosition(cursorPos);
}

void InputDialog::updateAfterBinaryLineEdit(QString)
{
    QString displayText = ui->binaryLineEdit->displayText();
    QString text = "";

    for (int i = 0; i < 19; i++) {
        if (displayText[i] == ' ' && (i%5)!=4)
            text += "0";
        else if (displayText[i] != ' ')
            text += displayText[i];

        if ((i+1) % 5 == 0) {
            text += " ";
        }
    }

    QStringList binary = text.split(" ");

    int newValue = (binary[0].toInt(nullptr, 2) << 12)
                   | (binary[1].toInt(nullptr, 2) << 8)
                   | (binary[2].toInt(nullptr, 2) << 4)
                   | (binary[3].toInt(nullptr, 2));
    m_value = newValue;

    int cursorPos = ui->binaryLineEdit->cursorPosition();
    ui->binaryLineEdit->setText(text);
    ui->binaryLineEdit->setCursorPosition(cursorPos);

    updateVisual();
}

void InputDialog::updateAfterDecimalLineEdit(QString)
{
    QString displayText = ui->decimalLineEdit->displayText();
    QString text = "";

    for (int i = 0; i < 5; i++) {
        if (displayText[i] == ' ')
            text += "0";
        else if (displayText[i] != ' ')
            text += displayText[i];
    }

    int newValue = text.toInt(nullptr, 10);
    if (newValue > 65535) {
        newValue = 65535;
        text = "65535";
    }
    m_value = newValue;

    int cursorPos = ui->decimalLineEdit->cursorPosition();
    ui->decimalLineEdit->setText(text);
    ui->decimalLineEdit->setCursorPosition(cursorPos);

    updateVisual();
}

void InputDialog::updateAfterChangingCheckboxes(bool)
{
    int newValue = 0;
    for (int i = 0; i < 16; i++) {
        QString name = QString("checkBox_%1").arg(i+1);

        QCheckBox *checkBox = findChild<QCheckBox *>(name);
        newValue <<= 1;
        newValue |= checkBox->isChecked() ? 1 : 0;
    }

    m_value = newValue;
    updateVisual();
}
