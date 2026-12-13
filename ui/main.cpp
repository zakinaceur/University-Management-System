#include <QApplication>
#include <QtDebug>

#include "AppStyle.h"
#include "LoginWindow.h"
#include "mainwindow.h"
#include "services/DataService.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("UNIDORMS"));
    QApplication::setOrganizationName(QStringLiteral("ENSIA"));

    if (!appstyle::apply(app)) {
        qWarning("UNIDORMS: a bundled font or the theme could not be loaded.");
    }

    DataService data(DataService::defaultFilePath());
    const bool corrupt = data.load() == DataService::LoadResult::Corrupt;

    // Sign in, use the app, and come back here after "Log out".
    bool again = true;
    while (again) {
        again = false;
        LoginWindow login(data);
        if (corrupt) {
            login.showProblem(QObject::tr("The data file could not be read. It was left "
                                          "untouched and changes will not be saved."));
        }
        if (login.exec() != QDialog::Accepted) {
            return 0;
        }
        MainWindow window(data);
        QObject::connect(&window, &MainWindow::logoutRequested, &window, [&] {
            again = true;
            window.close();
        });
        window.show();
        app.exec();
    }
    return 0;
}
