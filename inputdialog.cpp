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
        QAnyStringView svName(name);

        QCheckBox *checkBox = findChild<QCheckBox *>(svName);
        checkBox->setChecked(m_value & (1 << (15-i)));
    }

    ui->binaryLineEdit->setText(QString("%1 %2 %3 %4")
                                    .arg((m_value >> 12) & 16, 4, 2, '0')
                                    .arg((m_value >> 8)  & 16, 4, 2, '0')
                                    .arg((m_value >> 4)  & 16, 4, 2, '0')
                                    .arg(m_value         & 16, 4, 2, '0')
                                );
    ui->decimalLineEdit->setText(QString("%1").arg(m_value, 5, 10, '0'));
}

void InputDialog::updateBinaryLineEdit(QString newText)
{
    QStringList binary = newText.split(" ");

    int newValue = (binary[0].toInt(nullptr, 2) << 12)
                   | (binary[1].toInt(nullptr, 2) << 8)
                   | (binary[2].toInt(nullptr, 2) << 4)
                   | (binary[3].toInt(nullptr, 2));
    m_value = newValue;

    updateVisual();
}

void InputDialog::updateDecimalLineEdit(QString newText)
{
    int newValue = newText.toInt(nullptr, 10);
    if (newValue > 65535)
        newValue = 65535;
    m_value = newValue;

    updateVisual();
}

void InputDialog::updateCheckboxes(bool)
{
    m_value = 0;

    for (int i = 0; i < 16; i++) {
        QString name = QString("checkBox_%1").arg(i+1);
        QAnyStringView svName(name);

        QCheckBox *checkBox = findChild<QCheckBox *>(svName);
        m_value <<= 1;
        m_value |= checkBox->isChecked() ? 1 : 0;
    }

    updateVisual();
}
