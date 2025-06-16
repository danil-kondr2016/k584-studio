#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new ComputerStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , rom(new ComputerCodeModel(this))
    , cpu(new MicroprocessorUnit)
    , mpc(new MicroprogramController)
    , lm(new LogicalMuxer)
    , bt(new BusTransceiver)
{
    ui->setupUi(this);

    deviceStates->addDevice(bt);
    deviceStates->addDevice(cpu);
    deviceStates->addDevice(lm);
    deviceStates->addDevice(mpc);

    deviceCommands->addDevice(bt);
    deviceCommands->addDevice(cpu);
    deviceCommands->addDevice(lm);
    deviceCommands->addDevice(mpc);

    rom->addDevice(bt);
    rom->addDevice(cpu);
    rom->addDevice(lm);
    rom->addDevice(mpc);

    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setModel(rom);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete deviceStates;
    delete deviceCommands;
}
