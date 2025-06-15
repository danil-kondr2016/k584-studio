#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new DeviceStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , rom(new ReadOnlyMemoryModel(this))
    , cpu(new MicroprocessorUnit)
    , mpc(new MicroprogramController)
    , lm(new LogicalMuxer)
{
    ui->setupUi(this);

    deviceStates->addDevice(cpu);
    deviceStates->addDevice(lm);
    deviceStates->addDevice(mpc);

    deviceCommands->addDevice(cpu);
    deviceCommands->addDevice(lm);
    deviceCommands->addDevice(mpc);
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
