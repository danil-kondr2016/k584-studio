#ifndef INPUTDIALOG_H
#define INPUTDIALOG_H

#include <QDialog>

namespace Ui {
class InputDialog;
}

class InputDialog : public QDialog
{
    Q_OBJECT
    quint16 m_value;
public:
    explicit InputDialog(QWidget *parent = nullptr);
    ~InputDialog();

    quint16 value() const;

private:
    Ui::InputDialog *ui;

public slots:
    void setValue(quint16 newValue);
    void updateBinaryLineEdit(QString newText);
    void updateDecimalLineEdit(QString newText);
    void updateCheckboxes(bool);
    void updateVisual();
};

#endif // INPUTDIALOG_H
