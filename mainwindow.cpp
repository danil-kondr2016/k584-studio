#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new DeviceStateModel(this))
    , cpu(new MicroprocessorUnit)
{
    ui->setupUi(this);
    ui->treeView->setModel(deviceStates);
    deviceStates->addDevice(cpu);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete deviceStates;
}
