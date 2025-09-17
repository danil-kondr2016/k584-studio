/*
 * Copyright (c) 2025 Danila A. Kondratenko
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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QItemSelectionModel>

#include "computerstatemodel.h"
#include "devicecommandtreemodel.h"
#include "computercodemodel.h"
#include "computerstatemodel.h"
#include "devices/computer.h"
#include "devices/computerrunner.h"
#include "computercodeitemdelegate.h"
#include "inputdialog.h"
#include "aboutdialog.h"

#include <QFuture>
#include <QClipboard>

#include <QUrl>

#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void loadFile(QString filePath);

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;
    ComputerCodeItemDelegate *codeDelegate;
    std::unique_ptr<Computer> computer;
    std::unique_ptr<ComputerRunner> runner;
    ComputerCodeModel *rom;
    ComputerStateModel *deviceStates;
    DeviceCommandTreeModel *deviceCommands;
    QItemSelectionModel *microcodeSelectionModel;
    InputDialog *inputDialog;
    AboutDialog *aboutDialog;
    QMenu *contextMenu;

    QString currentFile;
    QUrl helpPath;

    QString displayCurrentFileName();
    void enableControlElements(bool enabled=true);

    bool saveIntoFile(QString filePath);
    QString defaultPath();
    QString getSaveFileName();

    void initHelpPath();

private Q_SLOTS:
    void singleStep();
    void startExecution();
    void pauseExecution();
    void resetComputer();
    void provideInput();
    void onExecutionTerminated();
    void runUntilCursor();

    void onCodeChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight,
                       const QList<int> &roles);
    void onCodeLoaded();
    bool trySaveChanges();
    void newFile();
    void openFile();
    void save();
    void saveAs();


    void onFileLoaded(QString filePath);

    void commandTreeItemActivated(const QModelIndex &index);

    void cut();
    void copy();
    void paste();
    void deleteLines();

    void setInsertMode(bool insertMode);
    void enablePasteButton(QClipboard::Mode mode);

    void microcodeViewContextMenu(QPoint position);
    void selectCodeRows(int start, int count);

    void openHelp();
    void about();

    void onInvalidInstruction(int IP);

Q_SIGNALS:
    void inputRequired();
    void executionTerminated();
    void invalidInstruction(int IP);

private:
    void reemitInputRequired() {
        Q_EMIT inputRequired();
    }

    void reemitExecutionTerminated() {
        Q_EMIT executionTerminated();
    }

    void reemitInvalidInstruction(int IP) {
        Q_EMIT invalidInstruction(IP);
    }
};
#endif // MAINWINDOW_H
