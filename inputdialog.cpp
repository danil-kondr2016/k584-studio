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
    ui->label->setText(QString("BinaryLineEdit text [%1]").arg(ui->binaryLineEdit->displayText()));
    for (int i = 0; i < 16; i++) {
        QString name = QString("checkBox_%1").arg(i+1);
        QAnyStringView svName(name);

        QCheckBox *checkBox = findChild<QCheckBox *>(svName);
        int bit = m_value & (1 << (15-i));
        checkBox->setChecked(bit);
    }

    QString newBinary = QString("%1 %2 %3 %4")
                            .arg((m_value >> 12) & 15, 4, 2, '0')
                            .arg((m_value >> 8)  & 15, 4, 2, '0')
                            .arg((m_value >> 4)  & 15, 4, 2, '0')
                            .arg(m_value         & 15, 4, 2, '0');

    int cursorPos = ui->binaryLineEdit->cursorPosition();
    ui->binaryLineEdit->setText(newBinary);
    ui->binaryLineEdit->setCursorPosition(cursorPos);

    cursorPos = ui->decimalLineEdit->cursorPosition();
    ui->decimalLineEdit->setText(QString("%1").arg(m_value, 5, 10, '0'));
    ui->decimalLineEdit->setCursorPosition(cursorPos);
}

void InputDialog::updateBinaryLineEdit(QString newText)
{
    QString displayText = ui->binaryLineEdit->displayText();
    QString text = "";

    for (int i = 0; i < 19; i++) {
        if (displayText[i] == " " && (i%5)!=4)
            text += "0";
        else if (displayText[i] != " ")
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

void InputDialog::updateDecimalLineEdit(QString newText)
{
    QString displayText = ui->decimalLineEdit->displayText();
    QString text = "";

    for (int i = 0; i < 5; i++) {
        if (displayText[i] == " ")
            text += "0";
        else if (displayText[i] != " ")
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

void InputDialog::updateCheckboxes(bool)
{
    int newValue = 0;
    for (int i = 0; i < 16; i++) {
        QString name = QString("checkBox_%1").arg(i+1);
        QAnyStringView svName(name);

        QCheckBox *checkBox = findChild<QCheckBox *>(svName);
        newValue <<= 1;
        newValue |= checkBox->isChecked() ? 1 : 0;
    }

    m_value = newValue;
    updateVisual();
}
