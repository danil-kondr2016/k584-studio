#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>
#include <QMessageBox>

#include <QThreadPool>
#include <QHeaderView>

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
    connect(computer, &Computer::executionTerminated, deviceStates, &ComputerStateModel::onExecutionTerminated);
    connect(computer, &Computer::executionTerminated, this, &MainWindow::onExecutionTerminated);

    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setItemDelegate(codeDelegate);
    ui->microcodeView->setModel(rom);

    int commentColumn = rom->columnCount(QModelIndex()) - 1;
    ui->microcodeView->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->microcodeView->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->microcodeView->header()->setSectionResizeMode(commentColumn, QHeaderView::Stretch);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::singleStep()
{
    computer->singleStep();
}

void MainWindow::provideInput()
{
    QMessageBox::critical(this, "Ошибка", "Ввод и вывод не реализованы");
    computer->cancelInput();
}

void MainWindow::startExecution()
{
    computer->executeUntil(-1);
    ui->stateTreeView->setEnabled(false);
    ui->cmdTreeView->setEnabled(false);
    ui->microcodeView->setEnabled(false);
}

void MainWindow::pauseExecution()
{
    computer->terminateExecution();
}

void MainWindow::resetComputer()
{
    computer->resetComputer();
}

void MainWindow::onExecutionTerminated()
{
    ui->stateTreeView->setEnabled(true);
    ui->cmdTreeView->setEnabled(true);
    ui->microcodeView->setEnabled(true);
}
