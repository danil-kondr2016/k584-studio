#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new DeviceStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , cpu(new MicroprocessorUnit)
{
    ui->setupUi(this);
    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    deviceStates->addDevice(cpu);
    deviceCommands->addDevice(cpu);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete deviceStates;
    delete deviceCommands;
}
