#include "mainwindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QOperatingSystemVersion>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QOperatingSystemVersion currentVersion = QOperatingSystemVersion::current();
    if (currentVersion.type() == QOperatingSystemVersion::Windows) {
        QStyle *style = nullptr;

        qDebug() << QStyleFactory::keys();

        if (currentVersion >= QOperatingSystemVersion::Windows7)
            style = QStyleFactory::create("windowsvista");
        if (!style)
            style = QStyleFactory::create("windows");
        if (style)
            qDebug() << style->name();

        if (style)
            QApplication::setStyle(style);
    }

    QTranslator qtTranslator;
    if (qtTranslator.load(QLocale::system(), "qtbase", "_", QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        a.installTranslator(&qtTranslator);

    QStringList arguments = QApplication::arguments();
    QCommandLineParser parser;
    parser.process(arguments);

    QStringList posArgs = parser.positionalArguments();
    QString filePath = posArgs.size() ? posArgs.at(0) : QString();

    MainWindow w;
    w.loadFile(filePath);
    w.show();

    return a.exec();
}
