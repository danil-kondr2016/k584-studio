#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "computerstatemodel.h"
#include "devicecommandtreemodel.h"
#include "computercodemodel.h"
#include "computer.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    ComputerStateModel *deviceStates;
    DeviceCommandTreeModel *deviceCommands;
    ComputerCodeModel *rom;
    Computer *computer;

private slots:
    void singleStep();
    void provideInput();
};
#endif // MAINWINDOW_H
