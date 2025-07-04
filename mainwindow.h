#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QItemSelectionModel>

#include "computerstatemodel.h"
#include "devicecommandtreemodel.h"
#include "computercodemodel.h"
#include "computerstatemodel.h"
#include "computer.h"
#include "computercodeitemdelegate.h"
#include "inputdialog.h"
#include "aboutdialog.h"

#include <QFuture>
#include <QClipboard>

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
    Computer *computer;
    ComputerCodeModel *rom;
    ComputerStateModel *deviceStates;
    DeviceCommandTreeModel *deviceCommands;
    QItemSelectionModel *microcodeSelectionModel;
    InputDialog *inputDialog;
    AboutDialog *aboutDialog;
    QMenu *contextMenu;

    QString currentFile;

    QString displayCurrentFileName();
    void enableControlElements(bool enabled=true);

private slots:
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

    void about();

    void invalidInstruction(int IP);
};
#endif // MAINWINDOW_H
