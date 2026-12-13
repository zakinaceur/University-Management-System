#include "AppStyle.h"

#include <QApplication>
#include <QFile>
#include <QFontDatabase>
#include <QPalette>
#include <QRegularExpression>
#include <QStyleFactory>
#include <QStyleHints>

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

    // The design is light only, whatever the system theme says.
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light);
#endif
    QPalette palette = app.palette();
    for (const QPalette::ColorRole role : {QPalette::Base, QPalette::Button, QPalette::ToolTipBase}) {
        palette.setColor(role, theme::Surface);
    }
    for (const QPalette::ColorRole role : {QPalette::WindowText, QPalette::Text,
                                           QPalette::ButtonText, QPalette::ToolTipText}) {
        palette.setColor(role, theme::Ink900);
    }
    palette.setColor(QPalette::Window, theme::Neutral100);
    palette.setColor(QPalette::AlternateBase, theme::Neutral100);
    palette.setColor(QPalette::Link, theme::Primary700);
    palette.setColor(QPalette::PlaceholderText, theme::Ink400);
    palette.setColor(QPalette::Highlight, theme::Primary100);
    palette.setColor(QPalette::HighlightedText, theme::Ink900);
    app.setPalette(palette);

    return applySheet(app) && ok;
}

bool applySheet(QApplication &app)
{
    QFile sheet(QStringLiteral(":/theme.qss"));
    if (!sheet.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    QString style = QString::fromUtf8(sheet.readAll());
    if (app.layoutDirection() == Qt::RightToLeft) {
        // Borders and corners change sides; text alignment mirrors by itself.
        static const QRegularExpression side(
            QStringLiteral("(border(?:-top|-bottom)?)-(left|right)"));
        QString mirrored;
        qsizetype done = 0;
        for (auto it = side.globalMatch(style); it.hasNext();) {
            const QRegularExpressionMatch found = it.next();
            mirrored += style.mid(done, found.capturedStart() - done) + found.captured(1)
                        + (found.captured(2) == "left" ? "-right" : "-left");
            done = found.capturedEnd();
        }
        style = mirrored + style.mid(done);
    }
    app.setStyleSheet(style);
    return true;
}
}
