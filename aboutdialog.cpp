#include "aboutdialog.h"
#include "ui_aboutdialog.h"

AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AboutDialog)
{
    ui->setupUi(this);
    versionStringText = ui->versionLabel->text();
}

void AboutDialog::setVersionString(QString version)
{
    ui->versionLabel->setText(versionStringText.arg(version));
}

AboutDialog::~AboutDialog()
{
    delete ui;
}
