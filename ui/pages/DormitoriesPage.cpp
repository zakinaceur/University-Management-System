#include "pages/DormitoriesPage.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPushButton>
#include <QSet>
#include <QTabWidget>
#include <QTime>
#include <QToolButton>
#include <QVBoxLayout>

#include "Theme.h"
#include "pages/DormitoryForms.h"
#include "services/DataService.h"
#include "widgets/CardTable.h"
#include "widgets/Controls.h"
#include "widgets/FitBox.h"

namespace
{
constexpr int CardHeight = 224;
constexpr int BlockRow = 48;
constexpr int PagerHeight = 48;
QString qs(const std::string &text) { return QString::fromStdString(text); }
int percent(double rate) { return qRound(rate * 100); }

bool restaurantOpen(const Restaurant &restaurant)
{
    const int day = QDate::currentDate().dayOfWeek() - 1;
    const QTime now = QTime::currentTime();
    for (const Meal &meal : restaurant.getMenu().getMealsForDay(day)) {
        if (now >= QTime::fromString(qs(meal.startTime), "HH:mm")
            && now <= QTime::fromString(qs(meal.endTime), "HH:mm")) {
            return true;
        }
    }
    return false;
}
}

DormitoriesPage::DormitoriesPage(DataService &data, QWidget *parent)
    : Page(data, tr("Dormitories"), parent)
{
    fillHeight();
}

QString DormitoriesPage::title() const
{
    return m_open > 0 ? tr("Dormitories / %1").arg(m_data.dormitoryName(m_open))
                      : tr("Dormitories");
}

void DormitoriesPage::reset()
{
    m_open = 0;
}

void DormitoriesPage::open(int dormitoryId)
{
    m_open = dormitoryId;
    m_tab = 0;
    m_blockPage = 0;
    m_rooms = RoomFilter();
    refresh();
    emit titleChanged();
}

void DormitoriesPage::refresh()
{
    clearPage();
    if (const Dormitory *dormitory = m_data.dormitory(m_open)) {
        showDetails(*dormitory);
    } else {
        m_open = 0;
        showList();
    }
    emit titleChanged();
}

void DormitoriesPage::showList()
{
    const auto &dormitories = m_data.university().getDormitories();
    int rooms = 0;
    for (const Dormitory &dormitory : dormitories) {
        rooms += dormitory.getRoomCount();
    }
    setHeading(tr("Dormitories"),
               tr("%1 dormitories · %2 rooms").arg(dormitories.size()).arg(rooms));

    QPushButton *add = ui::button(tr("Add dormitory"), "primary", "plus");
    connect(add, &QPushButton::clicked, this, [this] { forms::addDormitory(window(), m_data); });
    actions()->addWidget(add);

    if (dormitories.empty()) {
        body()->addWidget(ui::emptyState("building", tr("No dormitories yet"),
                                         tr("Add one to start creating rooms.")));
        body()->addStretch();
        return;
    }
    body()->addWidget(new FitBox(CardHeight, theme::CardGap, PagerHeight, 2,
                                 [this](int perPage) { return cards(perPage); }),
                      1);
}

QWidget *DormitoriesPage::cards(int perPage)
{
    const auto &dormitories = m_data.university().getDormitories();
    const int pages = qMax(1, int((int(dormitories.size()) + perPage - 1) / perPage));
    m_listPage = qBound(0, m_listPage, pages - 1);
    const int first = m_listPage * perPage;

    auto *content = new QWidget;
    auto *list = new QVBoxLayout(content);
    list->setContentsMargins(0, 0, 0, 0);
    list->setSpacing(12);
    auto *grid = new QGridLayout;
    grid->setSpacing(theme::CardGap);
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    int index = -1;
    for (const Dormitory &dormitory : dormitories) {
        ++index;
        if (index < first || index >= first + perPage) {
            continue;
        }
        const int id = dormitory.getId();
        const double rate = dormitory.getOccupancyRate();

        auto *card = new ClickableFrame(QStringLiteral("card"));
        card->setProperty("hoverable", true);
        card->setFixedHeight(CardHeight);
        auto *top = new QHBoxLayout;
        top->addWidget(ui::label(qs(dormitory.getName()), "h2"));
        top->addStretch();
        top->addWidget(restaurantOpen(dormitory.getRestaurant())
                           ? ui::badge(tr("Restaurant open"), "warning")
                           : ui::badge(tr("Restaurant closed"), "neutral"));

        auto *bottom = new QHBoxLayout;
        bottom->addWidget(ui::label(tr("%1 students · %2 rooms · %3 blocks")
                                        .arg(dormitory.getOccupiedBeds())
                                        .arg(dormitory.getRoomCount())
                                        .arg(dormitory.getBlockCount()), "small"));
        bottom->addStretch();
        QPushButton *view = ui::link(tr("View"));
        bottom->addWidget(view);

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(24, 20, 24, 16);
        layout->setSpacing(10);
        layout->addLayout(top);
        layout->addWidget(ui::label(qs(dormitory.getAddress()), "muted"));
        layout->addWidget(ui::bar(rate, rate >= 0.9 ? "almost" : ""));
        layout->addWidget(ui::label(tr("%1% occupied").arg(percent(rate)), "strong"));
        layout->addLayout(bottom);

        connect(card, &ClickableFrame::clicked, this, [this, id] { open(id); });
        connect(view, &QPushButton::clicked, this, [this, id] { open(id); });
        grid->addWidget(card, (index - first) / 2, (index - first) % 2);
    }
    list->addLayout(grid);
    if (pages > 1) {
        list->addWidget(ui::pager(m_listPage, pages,
                                  [this](int target) {
                                      m_listPage = target;
                                      refresh();
                                  }),
                        0, Qt::AlignHCenter);
    }
    return content;
}

// The blocks that fit, with a pager when there are more.
QWidget *DormitoriesPage::blockList(int dormitoryId, bool withActions)
{
    return new FitBox(BlockRow, 0, 44 + 2 + PagerHeight, 1,
                      [this, dormitoryId, withActions](int perPage) {
                          const Dormitory *dormitory = m_data.dormitory(dormitoryId);
                          return dormitory ? blockTable(*dormitory, withActions, perPage)
                                           : new QWidget;
                      });
}

QWidget *DormitoriesPage::blockTable(const Dormitory &dormitory, bool withActions, int perPage)
{
    const int id = dormitory.getId();
    const int pages = qMax(1, (dormitory.getBlockCount() + perPage - 1) / perPage);
    m_blockPage = qBound(0, m_blockPage, pages - 1);
    const int first = m_blockPage * perPage;
    int index = -1;
    auto *table = new CardTable({5, 4, 4, 4, 3},
        withActions ? QStringList{tr("Block"), tr("Rooms"), tr("Students"), tr("Occupancy"),
                                  tr("Actions")}
                    : QStringList{tr("Block"), tr("Floors"), tr("Rooms"), tr("Occupancy"),
                                  QString()});
    for (const Block &block : dormitory.getBlocks()) {
        ++index;
        if (index < first || index >= first + perPage) {
            continue;
        }
        const QString name = qs(block.getName());
        QSet<int> floors;
        for (const Room &room : block.getRooms()) {
            floors.insert(room.getFloor());
        }
        QToolButton *more = nullptr;
        if (withActions) {
            more = ui::iconButton("more", theme::Ink600, tr("Actions"), 18);
            connect(more, &QToolButton::clicked, this, [this, id, name, more] {
                QMenu menu(this);
                QAction *view = menu.addAction(tr("View"));
                QAction *edit = menu.addAction(tr("Edit"));
                QAction *remove = menu.addAction(tr("Delete"));
                QAction *picked = menu.exec(more->mapToGlobal(QPoint(0, more->height())));
                if (picked == view) {
                    emit blockRequested(id, name);
                } else if (picked == edit) {
                    forms::renameBlock(window(), m_data, id, name);
                } else if (picked == remove) {
                    forms::deleteBlock(window(), m_data, id, name);
                }
            });
        }
        ClickableFrame *row = table->addRow(
            {ui::label(tr("Block %1").arg(name), "medium"),
             ui::label(QString::number(withActions ? block.getRoomCount() : int(floors.size()))),
             ui::label(QString::number(withActions ? block.getOccupiedBeds()
                                                   : block.getRoomCount())),
             ui::label(tr("%1%").arg(percent(block.getOccupancyRate()))), more},
            BlockRow);
        row->setProperty("hoverable", true);
        connect(row, &ClickableFrame::clicked, this,
                [this, id, name] { emit blockRequested(id, name); });
    }
    if (dormitory.getBlockCount() == 0) {
        table->addBody(ui::emptyState("building", tr("No blocks yet"),
                                      tr("Add a block to create rooms.")));
    }
    if (pages > 1) {
        table->addFooter(ui::pager(m_blockPage, pages, [this](int target) {
            m_blockPage = target;
            refresh();
        }));
    }
    return table;
}

void DormitoriesPage::showDetails(const Dormitory &dormitory)
{
    const int id = dormitory.getId();
    setHeading(qs(dormitory.getName()), qs(dormitory.getAddress()),
               ui::badge(tr("Active"), "success"));

    QPushButton *edit = ui::button(tr("Edit"), "secondary");
    QPushButton *add = ui::button(tr("Add block"), "primary", "plus");
    connect(edit, &QPushButton::clicked, this,
            [this, id] { forms::editDormitory(window(), m_data, id); });
    connect(add, &QPushButton::clicked, this,
            [this, id] { forms::addBlock(window(), m_data, id); });
    actions()->addWidget(edit);
    actions()->addWidget(add);

    auto *tabs = new QTabWidget;
    auto newTab = [tabs](const QString &name) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 20, 0, 0);
        layout->setSpacing(20);
        tabs->addTab(page, name);
        return layout;
    };

    QVBoxLayout *overview = newTab(tr("Overview"));
    const double rate = dormitory.getOccupancyRate();
    auto *stats = new QHBoxLayout;
    stats->setSpacing(theme::CardGap);
    stats->addWidget(ui::statCard(tr("Capacity"), QString::number(dormitory.getTotalCapacity()),
                                  tr("Total beds"), "door"), 1);
    stats->addWidget(ui::statCard(tr("Occupied beds"),
                                  QString::number(dormitory.getOccupiedBeds()),
                                  tr("%1% of capacity").arg(percent(rate)), "door"), 1);
    stats->addWidget(ui::statCard(tr("Available beds"),
                                  QString::number(dormitory.getAvailableBeds()),
                                  tr("Ready to assign"), "door"), 1);
    overview->addLayout(stats);
    QFrame *occupancy = ui::card();
    auto *occupancyLayout = new QVBoxLayout(occupancy);
    occupancyLayout->setContentsMargins(20, 20, 20, 20);
    occupancyLayout->setSpacing(12);
    occupancyLayout->addWidget(ui::label(tr("Occupancy — %1%").arg(percent(rate)), "h3"));
    occupancyLayout->addWidget(ui::bar(rate, rate >= 0.9 ? "almost" : ""));
    overview->addWidget(occupancy);
    overview->addWidget(blockList(id, false), 1);

    QVBoxLayout *blocks = newTab(tr("Blocks"));
    blocks->addWidget(blockList(id, true), 1);

    QVBoxLayout *rooms = newTab(tr("Rooms"));
    m_rooms.dormitoryId = id;
    auto *view = new RoomsView(m_data, m_rooms, true);
    connect(view, &RoomsView::roomRequested, this, &Page::roomRequested);
    rooms->addWidget(view, 1);

    QVBoxLayout *food = newTab(tr("Restaurant"));
    const Restaurant &restaurant = dormitory.getRestaurant();
    QFrame *card = ui::card();
    auto *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(24, 24, 24, 24);
    cardLayout->setSpacing(8);
    cardLayout->addWidget(ui::label(qs(restaurant.getName()), "h2"));
    cardLayout->addWidget(ui::label(tr("One restaurant per dormitory"), "muted"));
    const int day = QDate::currentDate().dayOfWeek() - 1;
    int served = 0;
    for (const Meal &meal : restaurant.getMenu().getMealsForDay(day)) {
        // The marks keep "07:00 – 09:00" in order in right-to-left text.
        const QString hours = QChar(0x200E) + qs(meal.startTime) + QStringLiteral(" – ")
                              + qs(meal.endTime) + QChar(0x200E);
        cardLayout->addWidget(ui::detailRow(ui::mealName(served++), hours, true));
    }
    QPushButton *manage = ui::button(tr("Manage menu"), "primary");
    connect(manage, &QPushButton::clicked, this, [this, id] { emit menuRequested(id); });
    cardLayout->addSpacing(8);
    cardLayout->addWidget(manage, 0, Qt::AlignLeft);
    food->addWidget(card);
    food->addStretch();

    tabs->setCurrentIndex(m_tab);
    connect(tabs, &QTabWidget::currentChanged, this, [this](int index) { m_tab = index; });
    body()->addWidget(tabs, 1);
}
