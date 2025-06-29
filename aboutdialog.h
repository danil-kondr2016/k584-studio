#ifndef ABOUTDIALOG_H
#define ABOUTDIALOG_H

#include <QDialog>

namespace Ui {
class AboutDialog;
}

class AboutDialog : public QDialog
{
    Q_OBJECT
    QString versionStringText;

public:
    explicit AboutDialog(QWidget *parent = nullptr);
    ~AboutDialog();

    void setVersionString(QString version);
private:
    Ui::AboutDialog *ui;
};

#endif // ABOUTDIALOG_H
