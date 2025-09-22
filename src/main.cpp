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
/** \file main.cpp
 * \brief Главный файл приложения
 *
 *
 */

#include "ui/mainwindow.h"
#include "version.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QLibraryInfo>
#include <QOperatingSystemVersion>
#include <QStyleFactory>
#include <QTranslator>

/**
 * \brief Точка входа приложения.
 *
 * Запуск приложения начинается с функции main. Здесь создаётся
 * объект приложения, задаются параметры приложения с тем, чтобы
 * среда рабочего стола правильно его распознала, обрабатываются
 * аргументы и загружается главное окно.
 *
 * Здесь подгружаются стили окна, языковые строки и иконки 
 * пользовательского интерфейса, встроенные в приложение.
 *
 * \param argc количество аргументов
 * \param argv аргументы
 * \return 0 при успешном выполнении, не 0 - при ошибке
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("K584Studio");
    a.setApplicationDisplayName("K584 Studio");
    a.setApplicationVersion(K584StudioVersionString);
    a.setOrganizationDomain("danilakondr.ru");
    a.setDesktopFileName("ru.danilakondr.K584Studio");

    QOperatingSystemVersion currentVersion = QOperatingSystemVersion::current();
    if (currentVersion.type() == QOperatingSystemVersion::Windows) {
        QStyle *style = nullptr;

        if (currentVersion >= QOperatingSystemVersion::Windows7)
            style = QStyleFactory::create("windowsvista");
        if (!style)
            style = QStyleFactory::create("windows");
        if (style)
            QApplication::setStyle(style);
    }

    QTranslator qtTranslator;
    QTranslator qtBaseTranslator;
    if (qtTranslator.load(QLocale::system(), "qt", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        a.installTranslator(&qtTranslator);
    if (qtBaseTranslator.load(QLocale::system(), "qtbase", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        a.installTranslator(&qtBaseTranslator);

    QStringList arguments = QApplication::arguments();
    QCommandLineParser parser;
    parser.process(arguments);

    QStringList posArgs = parser.positionalArguments();
    QString filePath = posArgs.size() ? posArgs.at(0) : QString();

    QIcon::setThemeName("breeze");

    MainWindow w;
    w.loadFile(filePath);
    w.show();

    return a.exec();
}
