#include "pages/RoomsView.h"

#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSet>
#include <QVBoxLayout>

#include "Theme.h"
#include "dialogs/Dialogs.h"
#include "services/DataService.h"
#include "widgets/Avatar.h"
#include "widgets/CardTable.h"
#include "widgets/Controls.h"
#include "widgets/FitBox.h"
#include "widgets/Overlay.h"

namespace
{
constexpr int CardHeight = 154;
constexpr int TableRow = 48;
QString qs(const std::string &text) { return QString::fromStdString(text); }

struct Entry {
    const Block *block;
    const Room *room;
};

QLabel *stateBadge(RoomState state)
{
    return ui::badge(DataService::roomStateName(state),
                     state == RoomState::Available ? "success"
                     : state == RoomState::AlmostFull ? "warning"
                     : state == RoomState::Full ? "danger" : "neutral");
}
}

RoomsView::RoomsView(DataService &data, RoomFilter &filter, bool fixedDormitory, QWidget *parent)
    : QWidget(parent)
    , m_data(data)
    , m_filter(filter)
    , m_rooms(new QVBoxLayout)
{
    build(fixedDormitory);
}

void RoomsView::build(bool fixedDormitory)
{
    auto *dormitory = new QComboBox;
    for (const Dormitory &item : m_data.university().getDormitories()) {
        dormitory->addItem(tr("Dormitory: %1").arg(qs(item.getName()).remove("Dormitory ")),
                           item.getId());
    }
    if (dormitory->findData(m_filter.dormitoryId) < 0 && dormitory->count() > 0) {
        m_filter.dormitoryId = dormitory->itemData(0).toInt();
    }
    dormitory->setCurrentIndex(dormitory->findData(m_filter.dormitoryId));
    dormitory->setVisible(!fixedDormitory);

    auto *block = new QComboBox;
    auto *floor = new QComboBox;
    auto *state = new QComboBox;
    block->addItem(tr("Block: All"), QString());
    QSet<int> floors;
    if (const Dormitory *chosen = m_data.dormitory(m_filter.dormitoryId)) {
        for (const Block &item : chosen->getBlocks()) {
            block->addItem(tr("Block: %1").arg(qs(item.getName())), qs(item.getName()));
            for (const Room &room : item.getRooms()) {
                floors.insert(room.getFloor());
            }
        }
    }
    block->setCurrentIndex(qMax(0, block->findData(m_filter.block)));
    floor->addItem(tr("Floor: All"), 0);
    QList<int> sorted(floors.cbegin(), floors.cend());
    std::sort(sorted.begin(), sorted.end());
    for (const int level : sorted) {
        floor->addItem(tr("Floor: %1").arg(level), level);
    }
    floor->setCurrentIndex(qMax(0, floor->findData(m_filter.floor)));
    state->addItem(tr("Status: All"), -1);
    for (const RoomState item : {RoomState::Available, RoomState::AlmostFull, RoomState::Full,
                                 RoomState::Maintenance}) {
        state->addItem(tr("Status: %1").arg(DataService::roomStateName(item)), int(item));
    }
    state->setCurrentIndex(qMax(0, state->findData(m_filter.state)));

    QPushButton *grid = ui::button(tr("Grid"), m_filter.table ? "secondary" : "primary",
                                   QString(), true);
    QPushButton *table = ui::button(tr("Table"), m_filter.table ? "primary" : "secondary",
                                    QString(), true);

    auto *filters = new QHBoxLayout;
    filters->setSpacing(12);
    filters->addWidget(dormitory);
    filters->addWidget(block);
    filters->addWidget(floor);
    filters->addWidget(state);
    filters->addStretch();
    filters->addWidget(grid);
    filters->addWidget(table);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);
    layout->addLayout(filters);
    layout->addLayout(m_rooms, 1);

    auto changed = [this, block, floor, state] {
        m_filter.block = block->currentData().toString();
        m_filter.floor = floor->currentData().toInt();
        m_filter.state = state->currentData().toInt();
        m_filter.page = 0;
        emit filterChanged();
        rebuildRooms();
    };
    connect(block, &QComboBox::currentIndexChanged, this, changed);
    connect(floor, &QComboBox::currentIndexChanged, this, changed);
    connect(state, &QComboBox::currentIndexChanged, this, changed);
    connect(dormitory, &QComboBox::currentIndexChanged, this, [this, dormitory, block, floor] {
        m_filter.dormitoryId = dormitory->currentData().toInt();
        block->blockSignals(true);
        block->clear();
        block->addItem(tr("Block: All"), QString());
        if (const Dormitory *chosen = m_data.dormitory(m_filter.dormitoryId)) {
            for (const Block &item : chosen->getBlocks()) {
                block->addItem(tr("Block: %1").arg(qs(item.getName())), qs(item.getName()));
            }
        }
        block->blockSignals(false);
        m_filter.block.clear();
        m_filter.floor = floor->currentData().toInt();
        m_filter.page = 0;
        emit filterChanged();
        rebuildRooms();
    });
    auto view = [this, grid, table](bool asTable) {
        m_filter.table = asTable;
        ui::setFlag(grid, "variant", asTable ? "secondary" : "primary");
        ui::setFlag(table, "variant", asTable ? "primary" : "secondary");
        m_filter.page = 0;
        rebuildRooms();
    };
    connect(grid, &QPushButton::clicked, this, [view] { view(false); });
    connect(table, &QPushButton::clicked, this, [view] { view(true); });

    rebuildRooms();
}

// Rows of a table and cards of a grid need different boxes.
void RoomsView::rebuildRooms()
{
    ui::clear(m_rooms);
    const auto build = [this](int perPage) { return rooms(perPage); };
    constexpr int PagerHeight = 48;
    m_fit = m_filter.table
                ? new FitBox(TableRow, 0, 44 + 2 + PagerHeight, 1, build)
                : new FitBox(CardHeight, theme::CardGap, PagerHeight, 3, build);
    m_rooms->addWidget(m_fit);
}

QWidget *RoomsView::rooms(int perPage)
{
    auto *content = new QWidget;
    auto *list = new QVBoxLayout(content);
    list->setContentsMargins(0, 0, 0, 0);
    list->setSpacing(12);
    const Dormitory *dormitory = m_data.dormitory(m_filter.dormitoryId);
    QList<Entry> matches;
    if (dormitory) {
        for (const Block &block : dormitory->getBlocks()) {
            if (!m_filter.block.isEmpty() && qs(block.getName()) != m_filter.block) {
                continue;
            }
            for (const Room &room : block.getRooms()) {
                if ((m_filter.floor > 0 && room.getFloor() != m_filter.floor)
                    || (m_filter.state >= 0
                        && int(DataService::roomState(room)) != m_filter.state)) {
                    continue;
                }
                matches.append({&block, &room});
            }
        }
    }
    if (matches.isEmpty()) {
        list->addWidget(ui::emptyState("door", tr("No rooms here"),
                                       tr("Change the filters or add a block.")));
        return content;
    }

    const int pages = int((matches.size() + perPage - 1) / perPage);
    m_filter.page = qBound(0, m_filter.page, pages - 1);
    const int first = m_filter.page * perPage;
    const int last = qMin(first + perPage, int(matches.size()));
    const int dormitoryId = dormitory->getId();

    if (m_filter.table) {
        auto *table = new CardTable({3, 2, 2, 2, 2},
                                    QStringList{tr("Room"), tr("Block"), tr("Floor"),
                                                tr("Beds"), tr("Status")});
        for (int i = first; i < last; ++i) {
            const Room &room = *matches.at(i).room;
            const QString block = qs(matches.at(i).block->getName());
            const QString number = qs(room.getNumber());
            ClickableFrame *row = table->addRow(
                {ui::label(number, "mono"), ui::label(block),
                 ui::label(QString::number(room.getFloor())),
                 ui::label(tr("%1 / %2").arg(room.getOccupiedBeds()).arg(room.getCapacity())),
                 stateBadge(DataService::roomState(room))}, TableRow);
            row->setProperty("hoverable", true);
            connect(row, &ClickableFrame::clicked, this, [this, dormitoryId, block, number] {
                emit roomRequested(dormitoryId, block, number);
            });
        }
        list->addWidget(table);
    } else {
        auto *grid = new QGridLayout;
        grid->setSpacing(theme::CardGap);
        for (int column = 0; column < 3; ++column) {
            grid->setColumnStretch(column, 1);
        }
        for (int i = first; i < last; ++i) {
            const Room &room = *matches.at(i).room;
            const QString block = qs(matches.at(i).block->getName());
            const QString number = qs(room.getNumber());
            const QString key = block + '/' + number;
            const RoomState state = DataService::roomState(room);

            auto *card = new ClickableFrame(QStringLiteral("card"));
            card->setProperty("hoverable", true);
            card->setProperty("full", state == RoomState::Full);
            card->setProperty("muted", state == RoomState::Maintenance);
            card->setProperty("selected", m_filter.selected == key);
            card->setFixedHeight(CardHeight);

            auto *top = new QHBoxLayout;
            top->addWidget(ui::label(tr("Room %1").arg(number), "h3"));
            top->addStretch();
            top->addWidget(stateBadge(state));
            auto *middle = new QHBoxLayout;
            // With several blocks on screen the numbers repeat, so say which.
            middle->addWidget(ui::label(m_filter.block.isEmpty()
                ? tr("Block %1 · Floor %2").arg(block).arg(room.getFloor())
                : tr("Floor %1").arg(room.getFloor()), "small"));
            middle->addStretch();
            middle->addWidget(ui::label(tr("%1 / %2 beds").arg(room.getOccupiedBeds())
                                            .arg(room.getCapacity()), "small"));

            auto *layout = new QVBoxLayout(card);
            layout->setContentsMargins(16, 16, 16, 16);
            layout->setSpacing(10);
            layout->addLayout(top);
            layout->addLayout(middle);
            layout->addWidget(ui::bar(room.getOccupancyRate(),
                                      state == RoomState::Full ? "full"
                                      : state == RoomState::AlmostFull ? "almost" : ""));

            auto *bottom = new QHBoxLayout;
            if (state == RoomState::Maintenance) {
                bottom->addWidget(ui::label(tr("Closed for repairs"), "small"));
            } else {
                QList<const Student *> people;
                for (const long long id : room.getOccupantIds()) {
                    if (const Student *student = m_data.student(id)) {
                        people.append(student);
                    }
                }
                bottom->addWidget(ui::avatarStack(people), 0, Qt::AlignLeft);
                bottom->addStretch();
            }
            if (m_filter.selected == key && room.getAvailableBeds() > 0) {
                QPushButton *assign = ui::link(tr("+ Assign student"));
                bottom->addWidget(assign);
                connect(assign, &QPushButton::clicked, this, [this, dormitoryId, block, number] {
                    AssignDialog dialog(m_data, dormitoryId, block, number, 0, window());
                    Overlay::exec(window(), dialog);
                });
            }
            layout->addLayout(bottom);

            connect(card, &ClickableFrame::clicked, this,
                    [this, dormitoryId, block, number, key] {
                        m_filter.selected = key;
                        m_fit->rebuild();
                        emit roomRequested(dormitoryId, block, number);
                    });
            grid->addWidget(card, (i - first) / 3, (i - first) % 3);
        }
        list->addLayout(grid);
    }

    if (pages > 1) {
        list->addWidget(ui::pager(m_filter.page, pages,
                                  [this](int target) {
                                      m_filter.page = target;
                                      m_fit->rebuild();
                                  }),
                        0, Qt::AlignHCenter);
    }
    return content;
}
