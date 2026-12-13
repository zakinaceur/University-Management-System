#include "mainwindow.h"

#include <QAction>
#include <QHBoxLayout>
#include <QMenu>
#include <QRegularExpression>
#include <QScreen>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>

#include "Theme.h"
#include "pages/DashboardPage.h"
#include "pages/DormitoriesPage.h"
#include "pages/RestaurantPage.h"
#include "pages/RoomsPage.h"
#include "pages/StudentsPage.h"
#include "panels/Panels.h"
#include "services/DataService.h"
#include "widgets/Overlay.h"
#include "widgets/Sidebar.h"
#include "widgets/Toast.h"
#include "widgets/TopBar.h"

MainWindow::MainWindow(DataService &data, QWidget *parent)
    : QMainWindow(parent)
    , m_data(data)
    , m_sidebar(new Sidebar)
    , m_topBar(new TopBar)
    , m_stack(new QStackedWidget)
    , m_dashboard(new DashboardPage(data))
    , m_students(new StudentsPage(data))
    , m_dormitories(new DormitoriesPage(data))
    , m_rooms(new RoomsPage(data))
    , m_restaurant(new RestaurantPage(data))
{
    setWindowTitle(QStringLiteral("UNIDORMS"));

    auto *main = new QVBoxLayout;
    main->setSpacing(0);
    main->addWidget(m_topBar);
    main->addWidget(m_stack, 1);

    auto *central = new QWidget;
    auto *layout = new QHBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_sidebar);
    layout->addLayout(main, 1);
    setCentralWidget(central);
    m_toasts = new ToastStack(this);

    // Same order as PageId.
    addPage(m_dashboard);
    addPage(m_students);
    addPage(m_dormitories);
    addPage(m_rooms);
    addPage(m_restaurant);

    connect(m_sidebar, &Sidebar::pageRequested, this, [this](PageId id) {
        m_pages.at(int(id))->reset();
        showPage(id);
    });
    connect(m_dormitories, &DormitoriesPage::blockRequested, this,
            [this](int dormitoryId, const QString &block) {
                m_rooms->showBlock(dormitoryId, block);
                showPage(PageId::Rooms);
            });
    connect(m_topBar, &TopBar::searchSubmitted, this, &MainWindow::search);
    connect(m_topBar, &TopBar::languageChosen, this, &MainWindow::languageChosen);
    connect(m_topBar->logoutAction(), &QAction::triggered, this, &MainWindow::logoutRequested);
    m_topBar->setUserInitials(data.userInitials());
    QMenu *bell = m_topBar->notificationMenu();
    connect(bell, &QMenu::aboutToShow, this, [this, bell] {
        bell->clear();
        const auto &activities = m_data.university().getActivities();
        for (std::size_t i = 0; i < activities.size() && i < 5; ++i) {
            bell->addAction(DataService::activityText(activities[i].text));
        }
        if (activities.empty()) {
            bell->addAction(tr("Nothing new"))->setEnabled(false);
        }
    });

    // Queued: a change often comes from a button the rebuild is about to delete.
    connect(&data, &DataService::dataChanged, this, &MainWindow::refreshCurrent,
            Qt::QueuedConnection);
    connect(&data, &DataService::notify, m_toasts, &ToastStack::post);

    showPage(PageId::Dashboard);

    setMinimumSize(1280, 800);
    QSize preferred(1440, 1024);
    if (const QScreen *current = screen()) {
        preferred = preferred.boundedTo(current->availableSize());
    }
    resize(preferred);
}

void MainWindow::addPage(Page *page)
{
    page->setMaximumWidth(theme::ContentMaxWidth);

    auto *host = new QWidget;
    host->setObjectName(QStringLiteral("page"));
    auto *centred = new QHBoxLayout(host);
    centred->setContentsMargins(theme::PagePadding, theme::PagePadding,
                                theme::PagePadding, theme::PagePadding);
    centred->addStretch(1);
    centred->addWidget(page, 1000);
    centred->addStretch(1);

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(host);

    connect(page, &Page::pageRequested, this, &MainWindow::showPage);
    connect(page, &Page::studentRequested, this, &MainWindow::openStudent);
    connect(page, &Page::roomRequested, this, &MainWindow::openRoom);
    connect(page, &Page::titleChanged, this, &MainWindow::updateTitle);
    connect(page, &Page::menuRequested, this, [this](int dormitoryId) {
        m_restaurant->open(dormitoryId);
        showPage(PageId::Restaurant);
    });

    m_pages.append(page);
    m_stack->addWidget(scroll);
}

void MainWindow::showPage(PageId id)
{
    const int index = static_cast<int>(id);
    if (index < 0 || index >= m_pages.size()) {
        return;
    }
    m_stack->setCurrentIndex(index);
    m_sidebar->setCurrentPage(id);
    m_pages.at(index)->refresh();
    updateTitle();
}

void MainWindow::updateTitle()
{
    m_topBar->setTitle(m_pages.at(m_stack->currentIndex())->title());
}

void MainWindow::refreshCurrent()
{
    m_pages.at(m_stack->currentIndex())->refresh();
    updateTitle();
    if (m_panel) {
        m_panel->rebuild();
    }
}

void MainWindow::openStudent(long long id)
{
    openPanel(new StudentPanel(m_data, id));
}

void MainWindow::openRoom(int dormitoryId, const QString &block, const QString &room)
{
    openPanel(new RoomPanel(m_data, dormitoryId, block, room));
}

void MainWindow::openPanel(DrawerPanel *panel)
{
    if (m_overlay) {
        m_overlay->closeOverlay();
    }
    m_overlay = new Overlay(this);
    m_panel = panel;
    m_overlay->setPanel(panel);
    connect(panel, &DrawerPanel::closeRequested, m_overlay.data(), &Overlay::closeOverlay);
}

// A room number offers the matching rooms; anything else searches students.
void MainWindow::search(const QString &text)
{
    static const QRegularExpression roomNumber(QStringLiteral("^\\d{3}$"));
    if (roomNumber.match(text).hasMatch()) {
        QMenu menu(this);
        for (const Dormitory &dormitory : m_data.university().getDormitories()) {
            for (const Block &block : dormitory.getBlocks()) {
                if (!block.findRoom(text.toStdString())) {
                    continue;
                }
                const int id = dormitory.getId();
                const QString name = QString::fromStdString(block.getName());
                menu.addAction(tr("%1 · Block %2 · Room %3")
                                   .arg(m_data.dormitoryName(id), name, text),
                               this, [this, id, name, text] { openRoom(id, name, text); });
            }
        }
        if (!menu.isEmpty()) {
            menu.exec(m_topBar->mapToGlobal(QPoint(m_topBar->width() / 2 - 120,
                                                   m_topBar->height() - 8)));
            return;
        }
    }
    showPage(PageId::Students);
    m_students->search(text);
}
