#include <QApplication>
#include <QtDebug>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

#include "AppStyle.h"
#include "Language.h"
#include "LoginWindow.h"
#include "Theme.h"
#include "mainwindow.h"
#include "services/DataService.h"

namespace
{
// On a small or zoomed screen, draws the whole app a bit smaller so that every
// page fits in the window. Must run before the application is created.
void fitToScreen()
{
#ifdef Q_OS_WIN
    RECT area;
    if (qEnvironmentVariableIsSet("QT_SCALE_FACTOR")
        || !SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0)) {
        return;
    }
    const HDC screen = GetDC(nullptr);
    const double zoom = GetDeviceCaps(screen, LOGPIXELSY) / 96.0;
    ReleaseDC(nullptr, screen);
    constexpr int TitleBar = 32;
    const double width = (area.right - area.left) / zoom;
    const double height = (area.bottom - area.top) / zoom - TitleBar;
    const double scale = qMin(width / theme::WindowWidth, height / theme::WindowHeight);
    if (scale < 1.0) {
        qputenv("QT_SCALE_FACTOR", QByteArray::number(scale, 'f', 3));
    }
#endif
}
}

int main(int argc, char *argv[])
{
    fitToScreen();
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
            login.setWindowState(Qt::WindowMaximized);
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
            window.showMaximized();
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
