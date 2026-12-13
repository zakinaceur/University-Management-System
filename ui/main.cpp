#include <QApplication>
#include <QtDebug>

#include "AppStyle.h"
#include "Language.h"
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

    lang::apply(app, lang::current());

    DataService data(DataService::defaultFilePath());
    const bool corrupt = data.load() == DataService::LoadResult::Corrupt;

    // Sign in, use the app, and come back here after "Log out". Windows are
    // rebuilt after a change of language.
    bool signedIn = false;
    bool again = true;
    while (again) {
        again = false;
        QString language;
        if (!signedIn) {
            LoginWindow login(data);
            if (corrupt) {
                login.showProblem(QObject::tr("The data file could not be read. It was left "
                                              "untouched and changes will not be saved."));
            }
            const int result = login.exec();
            if (result == LoginWindow::ChangeLanguage) {
                language = login.chosenLanguage();
                again = true;
            } else if (result == QDialog::Accepted) {
                signedIn = true;
            } else {
                return 0;
            }
        }
        if (signedIn) {
            MainWindow window(data);
            QObject::connect(&window, &MainWindow::logoutRequested, &window, [&] {
                signedIn = false;
                again = true;
                window.close();
            });
            QObject::connect(&window, &MainWindow::languageChosen, &window,
                             [&](const QString &code) {
                                 language = code;
                                 again = true;
                                 window.close();
                             });
            window.show();
            app.exec();
        }
        // Only once the old windows are gone.
        if (!language.isEmpty()) {
            lang::save(language);
            lang::apply(app, language);
        }
    }
    return 0;
}
