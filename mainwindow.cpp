#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QHeaderView>
#include <QMessageBox>

#include <QFileDialog>
#include <QCloseEvent>

#include <QGuiApplication>
#include <QClipboard>

#include <QMenu>

#include "invalidformaterror.h"
#include "version.h"

static const QString UNNAMED("Безымянный.k584");

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , deviceStates(new ComputerStateModel(this))
    , deviceCommands(new DeviceCommandTreeModel(this))
    , computer(new Computer(this))
    , rom(new ComputerCodeModel(computer, this))
    , codeDelegate(new ComputerCodeItemDelegate(this))
    , microcodeSelectionModel(new QItemSelectionModel(rom))
    , inputDialog(new InputDialog(this))
    , contextMenu(new QMenu(this))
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
    connect(rom, &ComputerCodeModel::dataChanged, this, &MainWindow::onCodeChanged);
    connect(computer, &Computer::codeLoaded, this, &MainWindow::onCodeLoaded);
    connect(computer, &Computer::fileLoaded, this, &MainWindow::onFileLoaded);
    connect(rom, &ComputerCodeModel::linesPasted, this, &MainWindow::selectCodeRows);

    QClipboard *clipboard = QGuiApplication::clipboard();
    connect(clipboard, &QClipboard::changed, this, &MainWindow::enablePasteButton);

    ui->stateTreeView->setModel(deviceStates);
    ui->cmdTreeView->setModel(deviceCommands);
    ui->microcodeView->setItemDelegate(codeDelegate);
    ui->microcodeView->setModel(rom);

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
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (!trySaveChanges())
        event->ignore();
    else
        event->accept();
}

/* ************************* Исполнение кода ************************ */

void MainWindow::singleStep()
{
    computer->singleStep();
}

void MainWindow::provideInput()
{
    ui->stateTreeView->setEnabled(false);
    ui->cmdTreeView->setEnabled(false);
    ui->microcodeView->setEnabled(false);
    ui->new_2->setEnabled(false);
    ui->open->setEnabled(false);
    ui->save->setEnabled(false);
    ui->save_as->setEnabled(false);
    ui->cut->setEnabled(false);
    ui->copy->setEnabled(false);
    ui->delete_2->setEnabled(false);
    ui->start->setEnabled(false);
    ui->step->setEnabled(false);
    ui->run_until_cursor->setEnabled(false);
    ui->pause->setEnabled(true);

    inputDialog->setValue(0);

    int result = inputDialog->exec();
    if (result == QDialog::Rejected)
        computer->cancelInput();
    else {
        computer->setInput(inputDialog->value());
    }

    ui->stateTreeView->setEnabled(true);
    ui->cmdTreeView->setEnabled(true);
    ui->microcodeView->setEnabled(true);
    ui->new_2->setEnabled(true);
    ui->open->setEnabled(true);
    ui->save->setEnabled(true);
    ui->save_as->setEnabled(true);
    ui->cut->setEnabled(true);
    ui->copy->setEnabled(true);
    ui->delete_2->setEnabled(true);
    ui->start->setEnabled(true);
    ui->step->setEnabled(true);
    ui->run_until_cursor->setEnabled(true);
    ui->pause->setEnabled(false);
}

void MainWindow::startExecution()
{
    computer->executeUntil(-1);
    ui->stateTreeView->setEnabled(false);
    ui->cmdTreeView->setEnabled(false);
    ui->microcodeView->setEnabled(false);
    ui->new_2->setEnabled(false);
    ui->open->setEnabled(false);
    ui->save->setEnabled(false);
    ui->save_as->setEnabled(false);
    ui->cut->setEnabled(false);
    ui->copy->setEnabled(false);
    ui->delete_2->setEnabled(false);
    ui->start->setEnabled(false);
    ui->step->setEnabled(false);
    ui->run_until_cursor->setEnabled(false);
    ui->pause->setEnabled(true);
}

void MainWindow::runUntilCursor()
{
    QModelIndexList selectedRows = microcodeSelectionModel->selectedRows();

    if (selectedRows.size() == 0)
        return;

    int address = selectedRows[0].row();

    computer->executeUntil(address);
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
    ui->new_2->setEnabled(true);
    ui->open->setEnabled(true);
    ui->save->setEnabled(true);
    ui->save_as->setEnabled(true);
    ui->cut->setEnabled(true);
    ui->copy->setEnabled(true);
    ui->delete_2->setEnabled(true);
    ui->start->setEnabled(true);
    ui->step->setEnabled(true);
    ui->run_until_cursor->setEnabled(true);
    ui->pause->setEnabled(false);

    ui->microcodeView->scrollTo(rom->index(computer->address(), 0, QModelIndex()));
}

void MainWindow::onCodeChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight,
                               const QList<int> &roles)
{
    qDebug() << roles;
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
        computer->cleanCode();
    }
    else {
        try {
            computer->loadFile(filePath);
        }
        catch (InvalidFormatError &error) {
            computer->cleanCode();
            QMessageBox::critical(this, "Ошибка", QString("Не удалось открыть файл %1: неверный формат").arg(filePath));
        }
        catch (std::exception &error) {
            computer->cleanCode();
            QMessageBox::critical(this, "Ошибка", QString("Не удалось открыть файл %1").arg(filePath));
        }
    }
}

void MainWindow::newFile()
{
    if (!trySaveChanges())
        return;

    computer->cleanCode();
}

void MainWindow::openFile()
{
    if (!trySaveChanges())
        return;

    QString filePath = QFileDialog::getOpenFileName(this, "Открыть файл", QString(), "Файлы K584 Studio (*.k584);;Все файлы (*.*)");
    if (filePath.isEmpty())
        return;

    try {
        computer->loadFile(filePath);
    }
    catch (InvalidFormatError &error) {
        computer->cleanCode();
        QMessageBox::critical(this, "Ошибка", QString("Не удалось открыть файл %1: неверный формат").arg(filePath));
    }
    catch (std::exception &error) {
        computer->cleanCode();
        QMessageBox::critical(this, "Ошибка", QString("Не удалось открыть файл %1").arg(filePath));
    }
}

bool MainWindow::trySaveChanges()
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
        QString filePath = QFileDialog::getSaveFileName(this, "Сохранить файл", QString(), "Файлы K584 Studio (*.k584);;Все файлы (*.*)");
        try {
            computer->saveIntoFile(filePath);
            currentFile = filePath;
        }
        catch (QException &exception) {
            qDebug() << exception.what();
            QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить файл %1").arg(filePath));
            return false;
        }
    }

    return true;
}

void MainWindow::save()
{
    QString filePath;

    if (currentFile.isEmpty()) {
        filePath = QFileDialog::getSaveFileName(this, "Сохранить файл", QString(), "Файлы K584 Studio (*.k584);;Все файлы (*.*)");
    }
    else {
        filePath = currentFile;
    }

    try {
        computer->saveIntoFile(filePath);
        currentFile = filePath;
    }
    catch (QException &exception) {
        qDebug() << exception.what();
        QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить файл %1").arg(filePath));
    }
}

void MainWindow::saveAs()
{
    QString filePath;
    filePath = QFileDialog::getSaveFileName(this, "Сохранить файл", QString(), "Файлы K584 Studio (*.k584);;Все файлы (*.*)");

    try {
        computer->saveIntoFile(filePath);
        currentFile = filePath;
    }
    catch (QException &exception) {
        qDebug() << exception.what();
        QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить файл %1").arg(filePath));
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
    QString displayCurrentFile;

    currentFile = filePath;
    setWindowTitle(QString("%1[*] - K584 Studio").arg(displayCurrentFileName()));
}

void MainWindow::commandTreeItemActivated(const QModelIndex &index)
{
    CommandTree::Node *pointer = reinterpret_cast<CommandTree::Node *>(index.internalPointer());
    if (!pointer)
        return;

    if (pointer->opcode() == -1)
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
    QSet<int> itemSet;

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
    QSet<int> itemSet;

    for (const QModelIndex &row : selectedRows) {
        itemList.append(row.row());
        itemSet.insert(row.row());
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
    QSet<int> itemSet;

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

void MainWindow::about()
{
    QMessageBox::information(this,
                             "О программе",
                             QString("Программа K584 Studio %1\n"
                                     "Разработана студентом группы ИВТ-221 ОмГТУ Данилой А. Кондратенко в 2025 году")
                                 .arg(K584StudioVersionString));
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
