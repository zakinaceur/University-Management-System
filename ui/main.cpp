#include <QApplication>
#include <QtDebug>

#include "AppStyle.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("UNIDORMS"));
    QApplication::setOrganizationName(QStringLiteral("ENSIA"));

    if (!appstyle::apply(app)) {
        qWarning("UNIDORMS: a bundled font or the theme could not be loaded.");
    }

    MainWindow window;
    window.show();
    return app.exec();
}
