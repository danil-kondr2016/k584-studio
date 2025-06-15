#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "devicestatemodel.h"
#include "devicecommandtreemodel.h"
#include "readonlymemorymodel.h"
#include "cpu.h"
#include "mpc.h"
#include "lm.h"
#include "bt.h"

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
    DeviceCommandTreeModel *deviceCommands;
    ReadOnlyMemoryModel *rom;
    std::shared_ptr<MicroprocessorUnit> cpu;
    std::shared_ptr<MicroprogramController> mpc;
    std::shared_ptr<LogicalMuxer> lm;
    std::shared_ptr<BusTransceiver> bt;
};
#endif // MAINWINDOW_H
