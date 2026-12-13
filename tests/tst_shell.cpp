#include <QApplication>
#include <QFontDatabase>
#include <QFontInfo>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QStackedWidget>
#include <QtTest>

#include "AppStyle.h"
#include "Icons.h"
#include "Theme.h"
#include "mainwindow.h"

class ShellTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        QVERIFY(appstyle::apply(*qApp));
    }

    void bundledFontsAreUsed()
    {
        QVERIFY(QFontDatabase::families().contains("Inter"));
        QVERIFY(QFontDatabase::families().contains("JetBrains Mono"));
        QCOMPARE(QFontInfo(qApp->font()).family(), QString("Inter"));
    }

    void iconsRenderInTheRequestedColour()
    {
        for (const char *name : {"bell", "building", "chevron", "door", "home",
                                 "search", "users", "utensils"}) {
            const QImage image = icons::pixmap(name, theme::Primary700, 20).toImage();
            bool tinted = false;
            for (int y = 0; y < image.height() && !tinted; ++y) {
                for (int x = 0; x < image.width() && !tinted; ++x) {
                    const QColor pixel = image.pixelColor(x, y);
                    tinted = pixel.alpha() == 255 && pixel.rgb() == theme::Primary700.rgb();
                }
            }
            QVERIFY2(tinted, name);
        }
    }

    void sidebarSwitchesPageAndTitle()
    {
        MainWindow window;
        auto *stack = window.findChild<QStackedWidget *>();
        const auto buttons = window.findChildren<QPushButton *>("navItem");
        QVERIFY(stack);
        QCOMPARE(buttons.size(), 5);
        QCOMPARE(stack->currentIndex(), 0);

        const auto *topBar = window.findChild<QWidget *>("topBar");
        for (int i = 0; i < buttons.size(); ++i) {
            buttons.at(i)->click();
            QCOMPARE(stack->currentIndex(), i);
            QVERIFY(buttons.at(i)->isChecked());
            QCOMPARE(topBar->findChild<QLabel *>()->text(), buttons.at(i)->text());
        }
    }

    void fitsTheMinimumWindow()
    {
        MainWindow window;
        QCOMPARE(window.minimumSize(), QSize(1280, 800));
        QVERIFY(window.minimumSizeHint().width() <= 1280);
        QVERIFY(window.minimumSizeHint().height() <= 800);

        window.resize(1280, 800);
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        const auto buttons = window.findChildren<QPushButton *>("navItem");
        const auto *stack = window.findChild<QStackedWidget *>();
        for (auto *button : buttons) {
            button->click();
            QCoreApplication::processEvents();
            const auto *scroll = qobject_cast<QScrollArea *>(stack->currentWidget());
            QCOMPARE(scroll->horizontalScrollBar()->maximum(), 0);
        }
    }

    // Set UNIDORMS_SHOTS to a folder to get pictures of the shell for review.
    void screenshots()
    {
        const QString folder = qEnvironmentVariable("UNIDORMS_SHOTS");
        if (folder.isEmpty()) {
            QSKIP("UNIDORMS_SHOTS is not set");
        }
        MainWindow window;
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        for (const QSize size : {QSize(1440, 1024), QSize(1280, 800)}) {
            window.resize(size);
            QCoreApplication::processEvents();
            QVERIFY(window.grab().save(
                QStringLiteral("%1/shell-%2.png").arg(folder).arg(size.width())));
        }
    }
};

QTEST_MAIN(ShellTest)
#include "tst_shell.moc"
