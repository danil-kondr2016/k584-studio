#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QItemSelectionModel>

#include "computerstatemodel.h"
#include "devicecommandtreemodel.h"
#include "computercodemodel.h"
#include "computerstatemodel.h"
#include "computer.h"
#include "computercodeitemdelegate.h"

#include <QFuture>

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
    ComputerCodeItemDelegate *codeDelegate;
    Computer *computer;
    ComputerCodeModel *rom;
    ComputerStateModel *deviceStates;
    DeviceCommandTreeModel *deviceCommands;
    QItemSelectionModel *microcodeSelectionModel;

    QFuture<bool> execution;

private slots:
    void singleStep();
    void startExecution();
    void pauseExecution();
    void resetComputer();
    void provideInput();
    void onExecutionTerminated();
    void runUntilCursor();
};
#endif // MAINWINDOW_H
