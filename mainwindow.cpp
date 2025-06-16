#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new ComputerStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , computer(new Computer(this))
{
    rom = new ComputerCodeModel(computer, this);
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

    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setModel(rom);
}

MainWindow::~MainWindow()
{
    delete ui;
}
