#include <QApplication>
#include <QComboBox>
#include <QFontDatabase>
#include <QFontInfo>
#include <QLabel>
#include <QLineEdit>
#include <QPointer>
#include <QScopeGuard>
#include <QTimer>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QtTest>

#include "AppStyle.h"
#include "Icons.h"
#include "Language.h"
#include "LoginWindow.h"
#include "Theme.h"
#include "dialogs/Dialogs.h"
#include "dialogs/StudentDialog.h"
#include "mainwindow.h"
#include "pages/DormitoriesPage.h"
#include "pages/RestaurantPage.h"
#include "pages/RoomsPage.h"
#include "pages/StudentsPage.h"
#include "services/DataService.h"
#include "widgets/DateField.h"
#include "widgets/Overlay.h"

class AppTest : public QObject
{
    Q_OBJECT

    QTemporaryDir m_folder;

    QString dataFile(const char *name) const { return m_folder.filePath(name); }

    static QPushButton *linkNamed(const QWidget &parent, const QString &text)
    {
        for (auto *button : parent.findChildren<QPushButton *>("link")) {
            if (button->text() == text) {
                return button;
            }
        }
        return nullptr;
    }

    static StudentInput validStudent()
    {
        StudentInput input;
        input.firstName = "Lina";
        input.familyName = "Test";
        input.birthDate = "01/02/2005";
        input.gender = "Female";
        input.nationality = "Algerian";
        input.university = "ENSIA";
        input.academicYear = 2;
        input.email = "lina.test@ensia.edu.dz";
        return input;
    }

private slots:
    void initTestCase()
    {
        QApplication::setOrganizationName("UNIDORMS-test");
        QApplication::setApplicationName("UNIDORMS-test");
        QSettings().clear();
        QVERIFY(m_folder.isValid());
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
        for (const char *name : {"bell", "building", "chevron", "door", "home", "search",
                                 "users", "utensils", "plus", "pencil", "trash", "check", "x",
                                 "grip", "alert", "eye", "eye-off", "info", "more"}) {
            const QImage image = icons::pixmap(name, theme::Primary700, 20).toImage();
            bool painted = false;
            for (int y = 0; y < image.height() && !painted; ++y) {
                for (int x = 0; x < image.width() && !painted; ++x) {
                    painted = image.pixelColor(x, y).alpha() > 0;
                }
            }
            QVERIFY2(painted, name);
        }
    }

    void firstRunSeedsData()
    {
        DataService data(dataFile("seed.json"));
        QCOMPARE(data.load(), DataService::LoadResult::Created);
        QCOMPARE(data.university().getDormitories().size(), std::size_t(4));
        QVERIFY(data.university().getStudentCount() > 100);
        QVERIFY(QFile::exists(dataFile("seed.json")));
    }

    void onlyTheRightPasswordSignsIn()
    {
        DataService data(dataFile("login.json"));
        data.load();
        QVERIFY(!data.login("admin@ensia.edu.dz", "wrong").isEmpty());
        QVERIFY(!data.login("nobody@ensia.edu.dz", "admin123").isEmpty());
        QCOMPARE(data.login("admin@ensia.edu.dz", "admin123"), QString());

        // The same after the file has been read back.
        DataService again(dataFile("login.json"));
        QCOMPARE(again.load(), DataService::LoadResult::Loaded);
        QCOMPARE(again.login("admin@ensia.edu.dz", "admin123"), QString());
    }

    void loginWindowAcceptsOnlyValidCredentials()
    {
        DataService data(dataFile("window.json"));
        data.load();
        LoginWindow login(data);
        auto *email = login.findChild<QLineEdit *>("email");
        auto *password = login.findChild<QLineEdit *>("password");
        QVERIFY(email && password);
        email->setText("admin@ensia.edu.dz");
        password->setText("nope");
        login.findChild<QPushButton *>("signIn")->click();
        QCOMPARE(login.result(), int(QDialog::Rejected));

        password->setText("admin123");
        login.setAttribute(Qt::WA_DontShowOnScreen);
        login.show(); // Enter only reaches a visible default button
        QTest::keyClick(password, Qt::Key_Return);
        QCOMPARE(login.result(), int(QDialog::Accepted));
    }

    void signingUpCreatesAnAccountThatCanSignIn()
    {
        DataService data(dataFile("signup.json"));
        data.load();
        LoginWindow login(data);
        login.setAttribute(Qt::WA_DontShowOnScreen);
        login.show();
        linkNamed(login, "Create an account")->click();
        login.findChild<QLineEdit *>("fullName")->setText("Lina Test");
        login.findChild<QLineEdit *>("newEmail")->setText("lina.test@ensia.edu.dz");
        login.findChild<QLineEdit *>("newPassword")->setText("Secret123");
        auto *confirm = login.findChild<QLineEdit *>("confirmPassword");
        confirm->setText("Secret124");
        login.findChild<QPushButton *>("createAccount")->click();
        QCOMPARE(login.result(), int(QDialog::Rejected));

        confirm->setText("Secret123");
        QTest::keyClick(confirm, Qt::Key_Return);
        QCOMPARE(login.result(), int(QDialog::Accepted));
        QCOMPARE(data.userInitials(), QString("LT"));

        DataService again(dataFile("signup.json"));
        again.load();
        QCOMPARE(again.login("lina.test@ensia.edu.dz", "Secret123"), QString());
        // Weak passwords and taken emails are refused.
        QVERIFY(!again.signUp("Other Person", "other@ensia.edu.dz", "short", "short").isEmpty());
        QVERIFY(!again.signUp("Other Person", "lina.test@ensia.edu.dz", "Secret123",
                              "Secret123").isEmpty());
    }

    void studentsCanBeAddedEditedAndDeleted()
    {
        DataService data(dataFile("students.json"));
        data.load();
        StudentInput input = validStudent();
        input.birthDate = "31/02/2005";
        QVERIFY(data.validate(input).contains("birthDate"));
        QCOMPARE(data.addStudent(input), -1LL);

        const long long first = data.addStudent(validStudent());
        QVERIFY(first > 0);
        input = validStudent();
        input.firstName = "Nour";
        QVERIFY(data.updateStudent(first, input));
        QCOMPARE(data.student(first)->getFirstName(), std::string("Nour"));

        QVERIFY(data.deleteStudent(first));
        QVERIFY(!data.student(first));
        QVERIFY(data.addStudent(validStudent()) > first); // ids are never reused

        DataService again(dataFile("students.json"));
        again.load();
        QCOMPARE(again.university().getStudentCount(), data.university().getStudentCount());
    }

    void roomRulesHold()
    {
        DataService data(dataFile("rooms.json"));
        data.load();
        QCOMPARE(data.addBlock(1, "Z", 1, 2, 1), QString());
        const long long a = data.addStudent(validStudent());
        const long long b = data.addStudent(validStudent());

        QCOMPARE(data.assign(a, 1, "Z", "101"), QString());
        QVERIFY(!data.assign(b, 1, "Z", "101").isEmpty()); // full
        QVERIFY(!data.setMaintenance(1, "Z", "101", true).isEmpty()); // occupied
        QVERIFY(!data.deleteBlock(1, "Z").isEmpty());
        QVERIFY(!data.deleteDormitory(1).isEmpty());

        QCOMPARE(data.setMaintenance(1, "Z", "102", true), QString());
        QVERIFY(!data.assign(a, 1, "Z", "102").isEmpty());
        QCOMPARE(data.student(a)->getRoomNumber(), std::string("101")); // not moved

        QVERIFY(data.deleteStudent(a));
        QCOMPARE(data.room(1, "Z", "101")->getAvailableBeds(), 1); // bed freed
        QCOMPARE(data.deleteBlock(1, "Z"), QString());
    }

    void editingAMenuUnpublishesIt()
    {
        DataService data(dataFile("menu.json"));
        data.load();
        data.setPublished(1, true);
        Meal meal = data.dormitory(1)->getRestaurant().getMenu().getMeal(0, MealType::Lunch);
        meal.items = {"Couscous"};
        meal.note = "Vegetarian option";
        data.setMeal(1, 0, MealType::Lunch, meal);
        QVERIFY(!data.dormitory(1)->getRestaurant().isPublished());

        DataService again(dataFile("menu.json"));
        again.load();
        const Meal &saved =
            again.dormitory(1)->getRestaurant().getMenu().getMeal(0, MealType::Lunch);
        QCOMPARE(saved.items, meal.items);
        QCOMPARE(saved.note, meal.note);
    }

    void unreadableFileIsLeftAlone()
    {
        QFile file(dataFile("broken.json"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("{ not json");
        file.close();
        DataService data(dataFile("broken.json"));
        QCOMPARE(data.load(), DataService::LoadResult::Corrupt);
        data.addStudent(validStudent());
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArray("{ not json"));
    }

    void sidebarSwitchesPageAndTitle()
    {
        DataService data(dataFile("shell.json"));
        data.load();
        MainWindow window(data);
        auto *stack = window.findChild<QStackedWidget *>();
        const auto buttons = window.findChildren<QPushButton *>("navItem");
        QVERIFY(stack);
        QCOMPARE(buttons.size(), 5);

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
        DataService data(dataFile("size.json"));
        data.load();
        MainWindow window(data);
        QCOMPARE(window.minimumSize(), QSize(1280, 880));
        QVERIFY(window.minimumSizeHint().width() <= 1280);
        QVERIFY(window.minimumSizeHint().height() <= 880);

        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(1280, 800);
        window.show();
        const auto buttons = window.findChildren<QPushButton *>("navItem");
        const auto *stack = window.findChild<QStackedWidget *>();
        for (auto *button : buttons) {
            button->click();
            QCoreApplication::processEvents();
            const auto *scroll = qobject_cast<QScrollArea *>(stack->currentWidget());
            QVERIFY2(scroll->horizontalScrollBar()->maximum() == 0,
                     qPrintable(button->text()));
        }
    }

    void noPageNeedsScrolling_data()
    {
        QTest::addColumn<QString>("code");
        QTest::newRow("english") << "en";
        QTest::newRow("french") << "fr";
        QTest::newRow("arabic") << "ar";
    }

    // At the smallest window, with more of everything than fits on one screen.
    void noPageNeedsScrolling()
    {
        QFETCH(QString, code);
        lang::apply(*qApp, code);
        auto back = qScopeGuard([] { lang::apply(*qApp, "en"); });

        DataService data(dataFile(qPrintable("fit-" + code + ".json")));
        data.load();
        for (int i = 0; i < 20; ++i) {
            QCOMPARE(data.addDormitory(QString("Extra %1").arg(i), "Somewhere"), QString());
        }
        for (const char *block : {"E", "F", "G", "H", "I", "J"}) {
            QCOMPARE(data.addBlock(1, block, 1, 2, 4), QString());
        }

        MainWindow window(data);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(1280, 880);
        window.show();
        const auto *stack = window.findChild<QStackedWidget *>();
        auto check = [&](const QString &where) {
            for (int i = 0; i < 4; ++i) {
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                QCoreApplication::processEvents();
            }
            const auto *scroll = qobject_cast<QScrollArea *>(stack->currentWidget());
            const int over = scroll->verticalScrollBar()->maximum();
            const QString folder = qEnvironmentVariable("UNIDORMS_SHOTS");
            if (!folder.isEmpty()) {
                window.grab().save(QStringLiteral("%1/fit-%2-%3.png").arg(folder, code, where));
            }
            QVERIFY2(over == 0, qPrintable(QString("%1 is %2 px too tall").arg(where).arg(over)));
        };

        const auto buttons = window.findChildren<QPushButton *>("navItem");
        const char *names[] = {"dashboard", "students", "dormitories", "rooms", "restaurant"};
        for (int i = 0; i < buttons.size(); ++i) {
            buttons.at(i)->click();
            check(names[i]);
        }
        window.showPage(PageId::Rooms);
        for (auto *button : window.findChild<RoomsPage *>()->findChildren<QPushButton *>()) {
            if (button->text() == QCoreApplication::translate("RoomsView", "Table")) {
                button->click();
                break;
            }
        }
        check("rooms-table");
        window.showPage(PageId::Restaurant);
        auto *restaurant = window.findChild<RestaurantPage *>();
        for (int tab = 1; tab < 3; ++tab) {
            restaurant->findChild<QTabWidget *>()->setCurrentIndex(tab);
            check(QStringLiteral("restaurant-%1").arg(tab));
        }
        auto *dormitories = window.findChild<DormitoriesPage *>();
        window.showPage(PageId::Dormitories);
        dormitories->open(1);
        for (int tab = 0; tab < 4; ++tab) {
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            dormitories->findChild<QTabWidget *>()->setCurrentIndex(tab);
            check(QStringLiteral("dormitory-%1").arg(tab));
        }
    }

    // Presses every button and picks every list entry on every page, closing
    // whatever opens, to catch crashes that screenshots cannot.
    void clickingAroundIsSafe()
    {
        DataService data(dataFile("clicks.json"));
        data.load();
        data.login("admin@ensia.edu.dz", "admin123");
        MainWindow window(data);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();

        int opened = 0;
        QTimer closer;
        connect(&closer, &QTimer::timeout, &window, [&opened] {
            if (QWidget *popup = QApplication::activePopupWidget()) {
                popup->close();
                ++opened;
            } else if (auto *dialog = qobject_cast<QDialog *>(QApplication::activeModalWidget())) {
                dialog->reject();
                ++opened;
            }
        });
        closer.start(1);

        auto settle = [] {
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            QCoreApplication::processEvents();
        };
        int pressed = 0;
        auto pressAll = [&] {
            QList<QPointer<QAbstractButton>> found;
            for (auto *button : window.findChildren<QAbstractButton *>()) {
                if (button->isVisible() && button->objectName() != "navItem") {
                    found.append(button);
                }
            }
            for (const auto &button : found) {
                if (button && button->isVisible() && button->isEnabled()) {
                    button->click();
                    ++pressed;
                    settle();
                }
            }
        };
        auto pickAll = [&] {
            const int count = window.findChildren<QComboBox *>().size();
            for (int i = 0; i < count; ++i) {
                const auto boxes = window.findChildren<QComboBox *>();
                if (i >= boxes.size() || !boxes.at(i)->isVisible()
                    || boxes.at(i)->objectName() == "language") {
                    continue;
                }
                const QPointer<QComboBox> box = boxes.at(i);
                for (int entry = 0; box && entry < qMin(box->count(), 6); ++entry) {
                    box->setCurrentIndex(entry);
                    settle();
                }
                if (box) {
                    box->setCurrentIndex(0);
                    settle();
                }
            }
        };

        const auto nav = window.findChildren<QPushButton *>("navItem");
        for (auto *item : nav) {
            item->click();
            settle();
            pickAll();
            pressAll();
        }

        auto *dormitories = window.findChild<DormitoriesPage *>();
        for (int tab = 0; tab < 4; ++tab) {
            window.showPage(PageId::Dormitories);
            dormitories->open(1);
            settle();
            dormitories->findChild<QTabWidget *>()->setCurrentIndex(tab);
            settle();
            pressAll();
        }

        window.openRoom(1, "B", "204");
        settle();
        pressAll();
        window.openStudent(202600001);
        settle();
        pressAll();

        QVERIFY(pressed > 50);
        QVERIFY(opened > 5);
    }

    void typingAMenuSavesIt()
    {
        DataService data(dataFile("typing.json"));
        data.load();
        MainWindow window(data);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        window.showPage(PageId::Restaurant);
        auto *page = window.findChild<RestaurantPage *>();
        const int day = QDate::currentDate().dayOfWeek() - 1;

        auto *note = page->findChild<QLineEdit *>("mealNote");
        QVERIFY(note);
        note->setText("Vegetarian option");
        emit note->editingFinished();
        QCoreApplication::processEvents();
        QCOMPARE(data.dormitory(1)->getRestaurant().getMenu()
                     .getMeal(day, MealType::Breakfast).note,
                 std::string("Vegetarian option"));
        QVERIFY(!data.dormitory(1)->getRestaurant().isPublished());
        QCOMPARE(page->findChild<QLineEdit *>("mealNote"), note); // not rebuilt under the user
    }

    void familyNamesAreCapitals()
    {
        DataService data(dataFile("capitals.json"));
        data.load();
        const long long id = data.addStudent(validStudent());
        QCOMPARE(data.student(id)->getFamilyName(), std::string("TEST"));
        QCOMPARE(DataService::displayName(*data.student(id)), QString("Lina TEST"));
        QCOMPARE(DataService::displayName(*data.student(202600001)), QString("Yasmine BENALI"));

        StudentDialog dialog(data, 0);
        auto *family = dialog.findChild<QLineEdit *>("familyName");
        QTest::keyClicks(family, "haddad");
        QCOMPARE(family->text(), QString("HADDAD"));
    }

    void birthDateCanBeTypedOrLeftEmpty()
    {
        DateField field;
        QVERIFY(field.isEmpty());
        QCOMPARE(field.text(), QString());
        field.setAttribute(Qt::WA_DontShowOnScreen);
        field.show();
        field.setFocus();
        QTest::keyClicks(&field, "14032007");
        QCOMPARE(field.text(), QString("14/03/2007"));
    }

    void everyLanguageLoadsAndFits_data()
    {
        QTest::addColumn<QString>("code");
        QTest::addColumn<QString>("students");
        QTest::newRow("french") << "fr" << QString::fromUtf8("Étudiants");
        QTest::newRow("arabic") << "ar" << QString::fromUtf8("الطلبة");
    }

    void everyLanguageLoadsAndFits()
    {
        QFETCH(QString, code);
        QFETCH(QString, students);
        lang::apply(*qApp, code);
        auto back = qScopeGuard([] { lang::apply(*qApp, "en"); });
        QCOMPARE(qApp->layoutDirection(), code == "ar" ? Qt::RightToLeft : Qt::LeftToRight);

        DataService data(dataFile(qPrintable(code + ".json")));
        data.load();
        MainWindow window(data);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(1280, 800);
        window.show();
        const auto buttons = window.findChildren<QPushButton *>("navItem");
        QCOMPARE(buttons.at(1)->text(), students);
        QVERIFY(window.minimumSizeHint().width() <= 1280);
        const auto *stack = window.findChild<QStackedWidget *>();
        const QString folder = qEnvironmentVariable("UNIDORMS_SHOTS");
        auto shoot = [&folder, &code](QWidget &widget, const QString &name) {
            for (int i = 0; i < 4; ++i) {
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                QCoreApplication::processEvents();
            }
            if (!folder.isEmpty()) {
                widget.grab().save(QStringLiteral("%1/%2-%3.png").arg(folder, code, name));
            }
        };
        for (int i = 0; i < buttons.size(); ++i) {
            buttons.at(i)->click();
            shoot(window, QString::number(i));
            const auto *scroll = qobject_cast<QScrollArea *>(stack->currentWidget());
            QVERIFY2(scroll->horizontalScrollBar()->maximum() == 0,
                     qPrintable(buttons.at(i)->text()));
        }
        window.showPage(PageId::Students);
        window.openStudent(202600001);
        shoot(window, "drawer");

        StudentDialog add(data, 0);
        add.setAttribute(Qt::WA_DontShowOnScreen);
        add.show();
        shoot(add, "add");

        LoginWindow login(data);
        login.setAttribute(Qt::WA_DontShowOnScreen);
        login.show();
        login.resize(1280, 800);
        shoot(login, "login");
    }

    // Set UNIDORMS_SHOTS to a folder to get pictures of every screen.
    void screenshots()
    {
        const QString folder = qEnvironmentVariable("UNIDORMS_SHOTS");
        if (folder.isEmpty()) {
            QSKIP("UNIDORMS_SHOTS is not set");
        }
        DataService data(dataFile("shots.json"));
        data.load();
        auto shoot = [&folder](QWidget &widget, const QString &name) {
            for (int i = 0; i < 4; ++i) {
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                QCoreApplication::processEvents();
            }
            QVERIFY(widget.grab().save(QStringLiteral("%1/%2.png").arg(folder, name)));
        };
        auto open = [](QWidget &widget, const QSize &size) {
            widget.setAttribute(Qt::WA_DontShowOnScreen);
            widget.show();
            widget.resize(size);
        };

        LoginWindow login(data);
        open(login, {1440, 1024});
        shoot(login, "login");
        login.findChild<QLineEdit *>("email")->setText("admin@ensia.edu.dz");
        login.findChild<QLineEdit *>("password")->setText("wrong");
        login.signIn();
        shoot(login, "login-error");
        linkNamed(login, "Create an account")->click();
        shoot(login, "sign-up");

        MainWindow window(data);
        open(window, {1440, 1024});
        const auto buttons = window.findChildren<QPushButton *>("navItem");
        const char *names[] = {"dashboard", "students", "dormitories", "rooms", "restaurant"};
        for (int i = 0; i < buttons.size(); ++i) {
            buttons.at(i)->click();
            shoot(window, names[i]);
        }

        auto *restaurant = window.findChild<RestaurantPage *>();
        for (int tab = 1; tab < 3; ++tab) {
            restaurant->findChild<QTabWidget *>()->setCurrentIndex(tab);
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            shoot(window, QStringLiteral("restaurant-%1").arg(tab));
        }

        auto *dormitories = window.findChild<DormitoriesPage *>();
        window.showPage(PageId::Dormitories);
        dormitories->open(1);
        for (int tab = 0; tab < 4; ++tab) {
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            dormitories->findChild<QTabWidget *>()->setCurrentIndex(tab);
            shoot(window, QStringLiteral("dormitory-%1").arg(tab));
        }

        window.showPage(PageId::Students);
        window.openStudent(202600001);
        shoot(window, "student-drawer");
        window.openRoom(1, "B", "204");
        shoot(window, "room-drawer");

        StudentDialog add(data, 0);
        add.setAttribute(Qt::WA_DontShowOnScreen);
        add.show();
        shoot(add, "add-student");

        AssignDialog assign(data, 1, "B", "204", 0);
        assign.setAttribute(Qt::WA_DontShowOnScreen);
        assign.show();
        shoot(assign, "assign");

        delete window.findChild<Overlay *>();
        window.resize(1280, 800);
        for (int i = 0; i < buttons.size(); ++i) {
            buttons.at(i)->click();
            shoot(window, QStringLiteral("small-%1").arg(names[i]));
        }
    }
};

QTEST_MAIN(AppTest)
#include "tst_shell.moc"
