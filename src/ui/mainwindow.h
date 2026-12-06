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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QItemSelectionModel>

#include "computerstatemodel.h"
#include "devicecommandtreemodel.h"
#include "computercodemodel.h"
#include "computerrunner.h"
#include "computerstatemodel.h"
#include "devices/computer.h"
#include "computercodeitemdelegate.h"
#include "inputdialog.h"
#include "aboutdialog.h"

#include <QFuture>
#include <QClipboard>

#include <QUrl>

#include <memory>

/**
 * \defgroup ui Графический интерфейс
 *
 * Графический интерфейс пользователя используется для
 * взаимодействия с программой и основан на фреймворке Qt.
 * @{
 */

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * \brief Главное окно программы.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * Конструктор главного окна.
     * \param parent объект-родитель
     */
    MainWindow(QWidget *parent = nullptr);
    /**
     * Деструктор.
     */
    ~MainWindow();

    /**
     * \brief Загрузить файл.
     * \param filePath путь к файлу.
     */
    void loadFile(QString filePath);

protected:
    /**
     * \brief Обработчик события закрытия окна.
     *
     * При наличии несохранённых изменений будет задан вопрос о
     * необходимости сохранения изменений.
     * \param event событие
     */
    void closeEvent(QCloseEvent *event) override;

private:
    /**
     * Элементы графического интерфейса.
     */
    Ui::MainWindow *ui;
    /// Делегат элементов для программного кода микроЭВМ.
    ComputerCodeItemDelegate *codeDelegate;
    /// Компьютер.
    std::unique_ptr<Computer> computer;
    /// Исполнитель кода компьютера.
    ComputerRunner *runner;
    /// Модель кода компьютера, связанная с ПЗУ.
    ComputerCodeModel *rom;
    /// Модель состояния компьютера.
    ComputerStateModel *deviceStates;
    /// Модель дерева микрокоманд.
    DeviceCommandTreeModel *deviceCommands;
    /// Модель выбора элементов кода компьютера.
    QItemSelectionModel *microcodeSelectionModel;
    /// Диалоговое окно ввода значения на внешнюю шину.
    InputDialog *inputDialog;
    /// Диалоговое окно "О программе".
    AboutDialog *aboutDialog;
    /// Контекстное меню для кода компьютера.
    QMenu *contextMenu;

    /// Текущий файл.
    QString currentFile;
    /// Путь к руководству пользователя.
    QUrl helpPath;

    /**
     * \brief Получить отображаемое имя файла.
     */
    QString displayCurrentFileName();
    /**
     * \brief Включить или выключить элементы управления.
     * \param enabled true, если элементы надо включить, false - если надо выключить
     */
    void enableControlElements(bool enabled=true);

    /**
     * \brief Сохранить в файл.
     * \param filePath путь к файлу
     * \result true, если удалось сохранить, false - если нет
     */
    bool saveIntoFile(QString filePath);
    /**
     * \brief Получить путь по умолчанию.
     */
    QString defaultPath();
    /**
     * \brief Получить путь к сохраняемому файлу.
     */
    QString getSaveFileName();
    /**
     * \brief Получить путь к экспортируемому документу.
     */
    QString getExportFileName();

    /**
     * \brief Найти руководство пользователя.
     *
     * Руководство пользователя находится в файле под названием index.html
     * и может находиться по одному из следующих путей:
     *
     * \li prefix/share/doc/K584Studio/index.html
     * \li prefix/doc/K584Studio/index.html
     * \li prefix/doc/index.html
     * \li prefix/help/index.html
     *
     * Сегмент пути prefix определяется на основании пути к исполняемому
     * файлу K584Studio. Если этот исполняемый файл находится в папке bin,
     * то prefix является родительской директорией по отношению к
     * директории, в которой находится K584Studio, в противном случае это
     * директория, где находится сам исполняемый файл.
     */
    void initHelpPath();

private Q_SLOTS:
    /**
     * \brief Выполнить текущую микроинструкцию (шаг).
     */
    void singleStep();
    /**
     * \brief Запустить исполнение кода.
     */
    void startExecution();
    /**
     * \brief Приостановить исполнение кода.
     */
    void pauseExecution();
    /**
     * \brief Сбросить микроЭВМ.
     */
    void resetComputer();
    /**
     * \brief Предоставить ввод на внешнюю систему.
     */
    void provideInput();
    /**
     * Выполняется, когда выполнение кода завершено.
     */
    void onExecutionTerminated();
    /**
     * \brief Запустить до курсора (до первой выделенной строки кода).
     */
    void runUntilCursor();

    /**
     * Выполняется при изменении кода.
     * \param topLeft индекс левого верхнего элемента
     * \param bottomRight индекс правого нижнего элемента
     * \param roles список ролей
     */
    void onCodeChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight,
                       const QList<int> &roles);
    /**
     * Выполняется после окончания загрузки кода.
     */
    void onCodeLoaded();
    /**
     * \brief Спросить пользователя, нужно ли сохранить файл.
     *
     * Выполняется при создании нового файла, открытия другого файла
     * при наличии изменений в уже открытом, и попытке закрытия приложения.
     * Пользователю выводится сообщение вида "Файл microcode.k584 был
     * изменён. Сохранить изменения?", где предлагается три варианта:
     * - вариант "Да" означает, что изменения будут записаны в файл,
     *   если файл создан, но не сохранён на диск, будет запрошен путь
     *   к сохраняемому файлу, после чего пользователь продолжит выполнение
     *   операции;
     * - вариант "Нет" означает, что пользователь отказывается сохранить
     *   файл и хочет продолжить операцию;
     * - вариант "Отмена" означает, что пользователь отказывается продолжить
     *   операцию и сохранять файл.
     *
     * Если пользователь выбрал вариант "Отмена", либо при сохранении
     * произошла ошибка, возвращается false.
     *
     * \return true, если пользователь согласился с сохранением или 
     * отказался от сохранения, false - при отмене или ошибке сохранения
     */
    bool askForSavingChanges();
    /**
     * \brief Создать новый файл.
     */
    void newFile();
    /**
     * \brief Открыть файл.
     */
    void openFile();
    /**
     * \brief Сохранить файл.
     */
    void save();
    /**
     * \brief Сохранить файл с другим именем (Сохранить как...)
     */
    void saveAs();
    /**
     * \brief Экспортировать файл в Word.
     */
    void exportIntoWord();


    /**
     * Выполняется после окончания загрузки файла.
     * \param filePath путь к файлу
     */
    void onFileLoaded(QString filePath);

    /**
     * Выполняется при активации элемента дерева микрокоманд.
     * \param index индекс элемента дерева микрокоманд
     */
    void commandTreeItemActivated(const QModelIndex &index);

    /**
     * \brief Вырезать выбранные строки кода.
     */
    void cut();
    /**
     * \brief Скопировать выбранные строки кода.
     */
    void copy();
    /**
     * \brief Вставить выбранные строки кода.
     */
    void paste();
    /**
     * \brief Удалить выбранные строки кода.
     */
    void deleteLines();

    /**
     * \brief Включить или выключить режим вставки.
     * \param insertMode true, если надо включить, false - если надо выключить
     */
    void setInsertMode(bool insertMode);
    /**
     * \brief Включить или выключить кнопку вставки.
     * \param mode режим вставки
     */
    void enablePasteButton(QClipboard::Mode mode);

    /**
     * \brief Отобразить контекстное меню для микрокода.
     * \param position положение меню
     */
    void microcodeViewContextMenu(QPoint position);
    /**
     * \brief Выбрать строки кода.
     * \param start начальный адрес
     * \param count количество строк
     */
    void selectCodeRows(int start, int count);

    /**
     * \brief Открыть руководство пользователя.
     */
    void openHelp();
    /**
     * \brief Отобразить окно "О программе".
     */
    void about();

    /**
     * Выполняется при неправильной инструкции.
     * \param IP указатель инструкции
     */
    void onInvalidInstruction(int IP);
};

/** @} */

#endif // MAINWINDOW_H
