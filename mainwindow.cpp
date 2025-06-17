#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>
#include <QMessageBox>

#include <QThreadPool>
#include "steptask.h"
#include "rununtiltask.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new ComputerStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , computer(new Computer(this))
    , rom(new ComputerCodeModel(computer, this))
    , codeDelegate(new ComputerCodeItemDelegate(this))
{
    ui->setupUi(this);

    deviceStates->addComputerStateValue(computer->inputBus().lock());
    deviceStates->addComputerStateValue(computer->outputBus().lock());
    deviceStates->addComputerStateValue(computer->addressBus().lock());
    deviceStates->addDevice(computer->busTransceiver().lock());
    deviceStates->addDevice(computer->processor().lock());
    deviceStates->addDevice(computer->logicalMuxer().lock());
    deviceStates->addDevice(computer->microprogramController().lock());

    deviceCommands->addDevice(computer->busTransceiver().lock());
    deviceCommands->addDevice(computer->processor().lock());
    deviceCommands->addDevice(computer->logicalMuxer().lock());
    deviceCommands->addDevice(computer->microprogramController().lock());

    connect(computer, &Computer::inputRequired, this, &MainWindow::provideInput);
    connect(computer, &Computer::instructionExecuted, deviceStates, &ComputerStateModel::onInstructionExecuted);
    connect(computer, &Computer::computerReset, deviceStates, &ComputerStateModel::onInstructionExecuted);

    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setItemDelegate(codeDelegate);
    ui->microcodeView->setModel(rom);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::singleStep()
{
    QThreadPool::globalInstance()->start(new StepTask(computer));
}

void MainWindow::provideInput()
{
    QMessageBox::critical(this, "Ошибка", "Ввод и вывод не реализованы");
    computer->cancelInput();
}

void MainWindow::startExecution()
{
    QThreadPool::globalInstance()->start(new RunUntilTask(computer, -1));
}

void MainWindow::pauseExecution()
{
    computer->terminateExecution();
}

void MainWindow::resetComputer()
{
    computer->resetComputer();
}
