#include "AppStyle.h"

#include <QApplication>
#include <QFile>
#include <QFontDatabase>
#include <QPalette>
#include <QStyleFactory>

#include "Theme.h"

namespace
{
bool loadFonts()
{
    bool ok = true;
    for (const char *file : {":/fonts/Inter-Regular.ttf", ":/fonts/Inter-Medium.ttf",
                             ":/fonts/Inter-SemiBold.ttf", ":/fonts/JetBrainsMono-Regular.ttf"}) {
        ok = QFontDatabase::addApplicationFont(QString::fromLatin1(file)) >= 0 && ok;
    }
    return ok;
}
}

namespace appstyle
{
bool apply(QApplication &app)
{
    bool ok = loadFonts();

    // Fusion gives the same base look on every platform for QSS to build on.
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    QFont font;
    font.setFamilies({QStringLiteral("Inter"), QStringLiteral("Segoe UI")});
    font.setPixelSize(14);
    app.setFont(font);

    QPalette palette = app.palette();
    palette.setColor(QPalette::PlaceholderText, theme::Ink400);
    palette.setColor(QPalette::Highlight, theme::Primary100);
    palette.setColor(QPalette::HighlightedText, theme::Ink900);
    app.setPalette(palette);

    QFile sheet(QStringLiteral(":/theme.qss"));
    if (sheet.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app.setStyleSheet(QString::fromUtf8(sheet.readAll()));
    } else {
        ok = false;
    }
    return ok;
}
}
