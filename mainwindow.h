#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "devicestatemodel.h"
#include "devicecommandmodel.h"
#include "cpu.h"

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
    DeviceStateModel *deviceStates;
    DeviceCommandModel *deviceCommands;
    std::shared_ptr<MicroprocessorUnit> cpu;
};
#endif // MAINWINDOW_H
