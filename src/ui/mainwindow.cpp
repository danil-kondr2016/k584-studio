/*
 * Copyright (c) 2025, 2026 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>
#include <QMessageBox>

#include <QFileDialog>
#include <QCloseEvent>

#include <QGuiApplication>
#include <QClipboard>

#include <QMenu>
#include <QMimeData>
#include <QStandardPaths>

#include <QDesktopServices>
#include <QLibraryInfo>

#include "data/invalidformaterror.h"
#include "version.h"

#include "data/k584wordexporter.h"

static const QString UNNAMED("Безымянный.k584");

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , codeDelegate(new ComputerCodeItemDelegate(this))
    , computer(new Computer)
    , runner(new ComputerRunner(computer.get(), this))
    , rom(new ComputerCodeModel(computer.get(), runner, this))
    , deviceStates(new ComputerStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , microcodeSelectionModel(new QItemSelectionModel(rom))
    , inputDialog(new InputDialog(this))
    , aboutDialog(new AboutDialog(this))
    , contextMenu(new QMenu(this))
{
    ui->setupUi(this);

    deviceStates->addComputerStateValue(computer->inputBus().lock());
    deviceStates->addComputerStateValue(computer->outputBus().lock());
    deviceStates->addComputerStateValue(computer->externalBus().lock());
    deviceStates->addComputerStateValue(computer->addressBus().lock());
    deviceStates->addDevice(computer->busTransceiver().lock());
    deviceStates->addDevice(computer->processor().lock());
    deviceStates->addDevice(computer->logicalMuxer().lock());
    deviceStates->addDevice(computer->microprogramController().lock());

    deviceCommands->addDevice(computer->busTransceiver().lock());
    deviceCommands->addDevice(computer->processor().lock());
    deviceCommands->addDevice(computer->logicalMuxer().lock());
    deviceCommands->addDevice(computer->microprogramController().lock());

    connect(runner, &ComputerRunner::executionTerminated, deviceStates, &ComputerStateModel::onExecutionTerminated);
    connect(runner, &ComputerRunner::stateChanged, deviceStates, &ComputerStateModel::onExecutionTerminated);
    connect(runner, &ComputerRunner::executionTerminated, this, &MainWindow::onExecutionTerminated);
    connect(rom, &ComputerCodeModel::dataChanged, this, &MainWindow::onCodeChanged);
    connect(rom, &ComputerCodeModel::codeLoaded, this, &MainWindow::onCodeLoaded);
    connect(rom, &ComputerCodeModel::fileLoaded, this, &MainWindow::onFileLoaded);
    connect(rom, &ComputerCodeModel::linesPasted, this, &MainWindow::selectCodeRows);
    connect(ui->about_qt, &QAction::triggered, &QApplication::aboutQt);
    connect(runner, &ComputerRunner::inputRequired, this, &MainWindow::provideInput);
    connect(runner, &ComputerRunner::invalidInstruction, this, &MainWindow::onInvalidInstruction);

    QClipboard *clipboard = QGuiApplication::clipboard();
    connect(clipboard, &QClipboard::changed, this, &MainWindow::enablePasteButton);

    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setItemDelegate(codeDelegate);
    ui->microcodeView->setModel(rom);

    rom->setInsertMode(ui->insertMode->isChecked());

    int commentColumn = rom->columnCount(QModelIndex()) - 1;
    ui->microcodeView->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->microcodeView->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui->microcodeView->header()->resizeSections(QHeaderView::ResizeToContents);
    ui->microcodeView->header()->setSectionResizeMode(commentColumn, QHeaderView::Stretch);
    ui->microcodeView->setSelectionModel(microcodeSelectionModel);

    contextMenu->addAction(ui->cut);
    contextMenu->addAction(ui->copy);
    contextMenu->addAction(ui->paste);
    contextMenu->addAction(ui->delete_2);

    aboutDialog->setVersionString(K584StudioVersionString);
    initHelpPath();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initHelpPath()
{
    QFileInfo appDirInfo(QCoreApplication::applicationDirPath());

    if (appDirInfo.fileName() == "bin") {
        appDirInfo = QFileInfo(appDirInfo.absolutePath());
    }

    if (QFileInfo::exists(appDirInfo.absoluteFilePath() + "/share/doc/K584Studio/index.html")) {
        helpPath = QUrl::fromLocalFile(appDirInfo.absoluteFilePath() + "/share/doc/K584Studio/index.html");
    }
    else if (appDirInfo.exists(appDirInfo.absoluteFilePath() + "/doc/K584Studio/index.html")) {
        helpPath = QUrl::fromLocalFile(appDirInfo.absoluteFilePath() + "/doc/K584Studio/index.html");
    }
    else if (appDirInfo.exists(appDirInfo.absoluteFilePath() + "/doc/index.html")) {
        helpPath = QUrl::fromLocalFile(appDirInfo.absoluteFilePath() + "/doc/index.html");
    }
    else if (appDirInfo.exists(appDirInfo.absoluteFilePath() + "/help/index.html")) {
        helpPath = QUrl::fromLocalFile(appDirInfo.absoluteFilePath() + "/help/index.html");
    }
    else {
        helpPath = QUrl();
    }

    qDebug() << helpPath;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (!askForSavingChanges())
        event->ignore();
    else
        event->accept();
}

void MainWindow::enableControlElements(bool enabled)
{
    ui->stateTreeView->setEnabled(enabled);
    ui->cmdTreeView->setEnabled(enabled);
    ui->microcodeView->setEnabled(enabled);
    ui->new_2->setEnabled(enabled);
    ui->open->setEnabled(enabled);
    ui->save->setEnabled(enabled);
    ui->save_as->setEnabled(enabled);
    ui->cut->setEnabled(enabled);
    ui->copy->setEnabled(enabled);
    ui->delete_2->setEnabled(enabled);
    ui->start->setEnabled(enabled);
    ui->step->setEnabled(enabled);
    ui->run_until_cursor->setEnabled(enabled);
    ui->pause->setEnabled(!enabled);

    ui->microcodeView->setAttribute(Qt::WA_TransparentForMouseEvents, !enabled);
    ui->cmdTreeView->setAttribute(Qt::WA_TransparentForMouseEvents, !enabled);
    ui->stateTreeView->setAttribute(Qt::WA_TransparentForMouseEvents, !enabled);
}

/* ************************* Исполнение кода ************************ */

void MainWindow::singleStep()
{
    runner->singleStep();
}

void MainWindow::provideInput()
{
    enableControlElements(false);
    inputDialog->setValue(0);

    int result = inputDialog->exec();
    if (result == QDialog::Rejected)
        runner->cancelInput();
    else {
        runner->setInput(inputDialog->value());
    }

    enableControlElements();
}

void MainWindow::startExecution()
{
    runner->executeUntil(-2);
    enableControlElements(false);
}

void MainWindow::runUntilCursor()
{
    QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();

    if (selectedRows.size() == 0)
        return;

    int address = selectedRows[0].row();

    runner->executeUntil(address);
}

void MainWindow::pauseExecution()
{
    runner->terminateExecution();
}

void MainWindow::resetComputer()
{
    runner->resetComputer();
    ui->microcodeView->scrollTo(rom->index(0, 0, QModelIndex()));
}

void MainWindow::onExecutionTerminated()
{
    enableControlElements();
    ui->microcodeView->scrollTo(rom->index(computer->address(), 0, QModelIndex()));
}

void MainWindow::onCodeChanged(const QModelIndex &, const QModelIndex &,
                               const QList<int> &roles)
{
    if (!roles.isEmpty() && roles.contains(ComputerCode::CursorState))
        return;

    setWindowModified(true);
}

/* ************************ Загрузка файлов ************************ */

void MainWindow::onCodeLoaded()
{
    setWindowModified(false);
    ui->microcodeView->setWindowModified(false);
}

void MainWindow::loadFile(QString filePath)
{
    if (filePath.isEmpty()) {
        rom->clearCode();
    }
    else {
        rom->clearCode();

        try {
            rom->loadFile(filePath);
        }
        catch (InvalidFormatError &error) {
            rom->clearCode();
            QMessageBox::critical(this, "Ошибка", QString("Не удалось открыть файл %1: неверный формат").arg(filePath));
        }
        catch (std::exception &error) {
            rom->clearCode();
            QMessageBox::critical(this, "Ошибка", QString("Не удалось открыть файл %1").arg(filePath));
        }
    }
}

void MainWindow::newFile()
{
    if (!askForSavingChanges())
        return;

    rom->clearCode();
}

QString MainWindow::defaultPath()
{
    QString result = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    return result;
}

void MainWindow::openFile()
{
    if (!askForSavingChanges())
        return;

    QString filePath = QFileDialog::getOpenFileName(this, "Открыть файл", defaultPath(), "Файлы K584 Studio (*.k584);;Все файлы (*.*)");
    if (filePath.isEmpty())
        return;

    loadFile(filePath);
}

QString MainWindow::getSaveFileName()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Сохранить файл", defaultPath(), "Файлы K584 Studio (*.k584);;Все файлы (*.*)");
    if (!filePath.endsWith(".k584"))
        filePath += ".k584";
    return filePath;
}

QString MainWindow::getExportFileName()
{
    QString filePath = QFileDialog::getSaveFileName(this, "Экспорт в DOCX", defaultPath(), "Документы Microsoft Word (*.docx);;Все файлы (*.*)");
    if (!filePath.endsWith(".docx"))
        filePath += ".docx";
    return filePath;
}

bool MainWindow::askForSavingChanges()
{
    if (isWindowModified()) {
        QMessageBox::StandardButton answer = QMessageBox::warning(
            this,
            "Сохранение файла",
            QString("Файл %1 был изменён. Сохранить изменения?").arg(currentFile.isEmpty() ? UNNAMED : currentFile),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel, QMessageBox::Cancel);

        if (!answer)
            return false;

        if (answer == QMessageBox::Cancel)
            return false;

        if (answer == QMessageBox::No)
            return true;

        // answer == QMessageBox::Yes
        QString filePath = getSaveFileName();
        return saveIntoFile(filePath);
    }

    return true;
}

bool MainWindow::saveIntoFile(QString filePath)
{
    try {
        rom->saveIntoFile(filePath);
        currentFile = filePath;
    }
    catch (const QException &exception) {
        qDebug() << exception.what();
        QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить файл %1").arg(filePath));
        return false;
    }
    catch (const std::exception &exception) {
        qDebug() << exception.what();
        QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить файл %1").arg(filePath));
        return false;
    }

    return true;
}

void MainWindow::save()
{
    QString filePath;

    if (currentFile.isEmpty()) {
        filePath = getSaveFileName();
    }
    else {
        filePath = currentFile;
    }

    saveIntoFile(filePath);
}

void MainWindow::saveAs()
{
    QString filePath = getSaveFileName();
    saveIntoFile(filePath);
}

void MainWindow::exportIntoWord()
{
    QString filePath = getExportFileName();
    auto rom = computer.get()->rom();
    auto decoder = computer.get()->commandDecoder();
    K584WordExporter exporter(rom, decoder);
    QFileInfo path(filePath);

    bool result = exporter.saveInto(path.filesystemAbsoluteFilePath(), displayCurrentFileName().toStdString());
    if (result) {
        QMessageBox::information(this,
                                 QString("Экспорт в DOCX"),
                                 QString("Микропрограмма успешно экспортирована в файл %1").arg(filePath));
    }
    else {
        QMessageBox::critical(this,
                              QString("Экспорт в DOCX"),
                              QString("Произошла ошибка при экспорте микропрограммы в файл"));
    }
}

QString MainWindow::displayCurrentFileName()
{
    QString displayCurrentFile;

    if (currentFile.isEmpty()) {
        displayCurrentFile = UNNAMED;
    }
    else {
        QFileInfo info(currentFile);
        if (info.completeSuffix().isEmpty())
            displayCurrentFile = info.completeBaseName();
        else
            displayCurrentFile = info.completeBaseName() + "." + info.completeSuffix();
    }

    return displayCurrentFile;
}

void MainWindow::onFileLoaded(QString filePath)
{
    currentFile = filePath;
    setWindowTitle(QString("%1[*] - K584 Studio").arg(displayCurrentFileName()));
}

void MainWindow::commandTreeItemActivated(const QModelIndex &index)
{
    CommandTree::Node *pointer = reinterpret_cast<CommandTree::Node *>(index.internalPointer());
    if (!pointer)
        return;

    if (!pointer->hasOpcode())
        return;

    QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();

    if (selectedRows.size() == 0)
        return;

    int address = selectedRows[0].row();

    rom->setOpcode(address, pointer->objectId(), pointer->opcode());
}

/* ********************** Редактирование кода ********************** */

void MainWindow::cut()
{
    QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();
    QList<int> itemList;
    std::set<int> itemSet;

    for (const QModelIndex &row : selectedRows) {
        itemList.append(row.row());
        itemSet.insert(row.row());
    }

    rom->copyItems(itemList);
    rom->deleteItems(itemSet);
}

void MainWindow::copy()
{
    QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();
    QList<int> itemList;

    for (const QModelIndex &row : selectedRows) {
        itemList.append(row.row());
    }

    rom->copyItems(itemList);
}

void MainWindow::paste()
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    const QMimeData *data = clipboard->mimeData();

    if (data->hasFormat("application/vnd.k584-studio.clipboard")) {
        QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();
        if (selectedRows.size() == 0)
            return;
        int address = selectedRows[0].row();

        rom->dropMimeData(data, Qt::CopyAction, address, 0, QModelIndex());
    }
}

void MainWindow::deleteLines()
{
    QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();
    std::set<int> itemSet;

    for (const QModelIndex &row : selectedRows) {
        itemSet.insert(row.row());
    }

    rom->deleteItems(itemSet);
}

void MainWindow::setInsertMode(bool insertMode)
{
    rom->setInsertMode(insertMode);
}

void MainWindow::enablePasteButton(QClipboard::Mode mode)
{
    if (mode != QClipboard::Clipboard)
        return;

    if (!ui->start->isEnabled()) {
        // maybe code is being executed now
        ui->paste->setEnabled(false);
        return;
    }

    QClipboard *clipboard = QGuiApplication::clipboard();
    if (!clipboard->mimeData()) {
        ui->paste->setEnabled(false);
        return;
    }

    const QMimeData *data = clipboard->mimeData();
    if (!data->hasFormat("application/vnd.k584-studio.clipboard")) {
        ui->paste->setEnabled(false);
        return;
    }

    ui->paste->setEnabled(true);
}

void MainWindow::openHelp()
{
    if (!helpPath.isValid())
        QMessageBox::critical(this, QString("Ошибка"), QString("Файл справки не найден"));

    QDesktopServices::openUrl(helpPath);
}

void MainWindow::about()
{
    aboutDialog->exec();
}

void MainWindow::microcodeViewContextMenu(QPoint position)
{
    contextMenu->popup(ui->microcodeView->viewport()->mapToGlobal(position));
}

void MainWindow::selectCodeRows(int start, int count)
{
    microcodeSelectionModel->clear();
    if (!count)
        return;

    int last = start + count - 1;
    microcodeSelectionModel->select(rom->index(start, 0, QModelIndex()), QItemSelectionModel::Select | QItemSelectionModel::Current | QItemSelectionModel::Rows);
    for (int i = start; i <= last && i < N_INSTRUCTIONS; i++) {
        microcodeSelectionModel->select(rom->index(i, 0, QModelIndex()), QItemSelectionModel::Select | QItemSelectionModel::Rows);
    }
}

void MainWindow::onInvalidInstruction(int IP)
{
    QString message = QString("Неправильная инструкция по адресу %1").arg(IP);
    QMessageBox::critical(this, QString("Ошибка"), message);
}
