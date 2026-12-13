#include "Language.h"

#include <QApplication>
#include <QComboBox>
#include <QLibraryInfo>
#include <QLocale>
#include <QSettings>
#include <QTranslator>

#include "AppStyle.h"

namespace
{
const char Key[] = "language";
}

namespace lang
{
QString current()
{
    const QString code = QSettings().value(Key, QStringLiteral("en")).toString();
    return code == "fr" || code == "ar" ? code : QStringLiteral("en");
}

void save(const QString &code)
{
    QSettings().setValue(Key, code);
}

void apply(QApplication &app, const QString &code)
{
    static QTranslator ours;
    static QTranslator qts; // Qt's own buttons and menus
    app.removeTranslator(&ours);
    app.removeTranslator(&qts);

    const bool arabic = code == "ar";
    QLocale::setDefault(arabic ? QLocale(QLocale::Arabic, QLocale::Algeria)
                        : code == "fr" ? QLocale(QLocale::French, QLocale::France)
                                       : QLocale(QLocale::English, QLocale::UnitedKingdom));
    if (code != "en") {
        if (ours.load(QStringLiteral(":/i18n/unidorms_%1.qm").arg(code))) {
            app.installTranslator(&ours);
        }
        if (qts.load(QStringLiteral("qtbase_") + code,
                     QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
            app.installTranslator(&qts);
        }
    }
    app.setLayoutDirection(arabic ? Qt::RightToLeft : Qt::LeftToRight);
    appstyle::applySheet(app);
}

void fill(QComboBox *box)
{
    box->addItem(QStringLiteral("English"), QStringLiteral("en"));
    box->addItem(QStringLiteral("Français"), QStringLiteral("fr"));
    box->addItem(QStringLiteral("العربية"), QStringLiteral("ar"));
    box->setCurrentIndex(box->findData(current()));
}
}
