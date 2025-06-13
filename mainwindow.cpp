#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new DeviceStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , rom(new ReadOnlyMemoryModel(this))
    , cpu(new MicroprocessorUnit)
    , mpc(new MicroprogramController)
{
    ui->setupUi(this);
    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setModel(rom);
    deviceStates->addDevice(cpu);
    deviceStates->addDevice(mpc);
    deviceCommands->addDevice(cpu);
    deviceCommands->addDevice(mpc);
    rom->addDevice(cpu);
    rom->addDevice(mpc);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete deviceStates;
    delete deviceCommands;
}
