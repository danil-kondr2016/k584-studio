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

#ifndef ABOUTDIALOG_H
#define ABOUTDIALOG_H

#include <QDialog>

/** \addtogroup ui
 * @{
 */

namespace Ui {
class AboutDialog;
}

/**
 * \brief Диалоговое окно "О программе".
 */
class AboutDialog : public QDialog
{
    Q_OBJECT
    /// Строка версии, отображаемая в окне.
    QString versionStringText;

public:
    /**
     * Конструктор диалогового окна.
     * \param parent объект-родитель
     */
    explicit AboutDialog(QWidget *parent = nullptr);
    /**
     * Деструктор.
     */
    ~AboutDialog();

    /**
     * \brief Изменить строку версии.
     * \param version строка версии
     */
    void setVersionString(QString version);
private:
    /**
     * Элементы графического интерфейса.
     */
    Ui::AboutDialog *ui;
};

/** @} */

#endif // ABOUTDIALOG_H
