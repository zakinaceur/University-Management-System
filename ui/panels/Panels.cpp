#include "panels/Panels.h"

#include <QDate>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QTabWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include "Theme.h"
#include "dialogs/StudentDialog.h"
#include "services/DataService.h"
#include "widgets/Avatar.h"
#include "widgets/Controls.h"
#include "widgets/Overlay.h"

namespace
{
QString qs(const std::string &text) { return QString::fromStdString(text); }

QHBoxLayout *header(QLayout *left, DrawerPanel *panel)
{
    QToolButton *close = ui::iconButton("x", theme::Ink600, QObject::tr("Close"), 18);
    QObject::connect(close, &QToolButton::clicked, panel, &DrawerPanel::closeRequested);
    auto *row = new QHBoxLayout;
    row->addLayout(left, 1);
    row->addWidget(close, 0, Qt::AlignTop);
    return row;
}
}

DrawerPanel::DrawerPanel(DataService &data, QWidget *parent)
    : QWidget(parent)
    , m_data(data)
    , m_layout(new QVBoxLayout(this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
}

void DrawerPanel::rebuild()
{
    ui::clear(m_layout);
    auto *content = new QWidget;
    content->setObjectName(QStringLiteral("drawer"));
    auto *layout = new QVBoxLayout(content);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);
    fill(layout);

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setWidget(content);
    m_layout->addWidget(scroll);
}

StudentPanel::StudentPanel(DataService &data, long long id, QWidget *parent)
    : DrawerPanel(data, parent)
    , m_id(id)
{
    rebuild();
}

void StudentPanel::fill(QVBoxLayout *layout)
{
    const Student *student = m_data.student(m_id);
    if (!student) {
        emit closeRequested();
        return;
    }
    const StudentStatus status = DataService::status(*student);

    auto *names = new QVBoxLayout;
    names->setSpacing(4);
    names->addWidget(ui::label(DataService::displayName(*student), "h2"));
    names->addWidget(ui::label(QString::number(m_id), "monoMuted"));
    names->addWidget(status == StudentStatus::Active ? ui::badge(tr("Active"), "success")
                     : status == StudentStatus::Pending ? ui::badge(tr("Pending"), "warning")
                                                        : ui::badge(tr("Unassigned"), "neutral"),
                     0, Qt::AlignLeft);
    auto *top = new QHBoxLayout;
    top->setSpacing(12);
    top->addWidget(new Avatar(*student, 56), 0, Qt::AlignTop);
    top->addLayout(names, 1);
    layout->addLayout(header(top, this));

    auto *overview = new QWidget;
    auto *info = new QVBoxLayout(overview);
    info->setContentsMargins(0, 8, 0, 0);
    info->setSpacing(0);
    const BirthDate birth = student->getBirthDate();
    info->addWidget(ui::detailRow(tr("Full name"), DataService::displayName(*student)));
    info->addWidget(ui::detailRow(tr("Student ID"), QString::number(m_id), true));
    info->addWidget(ui::detailRow(tr("Date of birth"),
                                  QDate(birth.year, birth.month, birth.day).toString("dd/MM/yyyy")));
    info->addWidget(ui::detailRow(tr("Gender"), ui::genderName(qs(student->getGender()))));
    info->addWidget(ui::detailRow(tr("Nationality"),
                                  ui::nationalityName(qs(student->getNationality()))));
    info->addWidget(ui::detailRow(tr("University"), qs(student->getUniversityName())));
    info->addWidget(ui::detailRow(tr("Academic year"),
                                  tr("%1 year").arg(ui::ordinal(student->getAcademicYear()))));
    info->addWidget(ui::detailRow(tr("Email"), qs(student->getEmail())));

    QPushButton *edit = ui::button(tr("Edit"), "secondary");
    QPushButton *remove = ui::button(tr("Delete"), "danger");
    auto *actions = new QHBoxLayout;
    actions->setContentsMargins(0, 20, 0, 0);
    actions->setSpacing(12);
    actions->addWidget(edit);
    actions->addWidget(remove);
    actions->addStretch();
    info->addLayout(actions);
    info->addStretch();

    connect(edit, &QPushButton::clicked, this,
            [this] { StudentDialog::open(window(), m_data, m_id); });
    connect(remove, &QPushButton::clicked, this,
            [this] { StudentDialog::confirmDelete(window(), m_data, m_id); });

    auto *housing = new QWidget;
    auto *place = new QVBoxLayout(housing);
    place->setContentsMargins(0, 8, 0, 0);
    place->setSpacing(0);
    auto *moves = new QHBoxLayout;
    moves->setContentsMargins(0, 20, 0, 0);
    moves->setSpacing(12);
    QPushButton *change = ui::link(student->isAssigned() ? tr("Change room") : tr("Assign a room"));
    if (student->isAssigned()) {
        place->addWidget(ui::detailRow(tr("Dormitory"),
                                       m_data.dormitoryName(student->getDormitoryId())));
        place->addWidget(ui::detailRow(tr("Block"),
                                       tr("Block %1").arg(qs(student->getBlockName()))));
        place->addWidget(ui::detailRow(tr("Room"), qs(student->getRoomNumber()), true));
        place->addWidget(ui::detailRow(tr("Bed"), QString::number(student->getBed())));
        place->addWidget(ui::detailRow(tr("Check-in date"), qs(student->getCheckInDate())));
        QPushButton *out = ui::button(tr("Remove from room"), "secondary");
        connect(out, &QPushButton::clicked, this, [this] { m_data.unassign(m_id); });
        moves->addWidget(out);
    } else {
        place->addWidget(ui::label(tr("This student does not have a room yet."), "muted"));
    }
    connect(change, &QPushButton::clicked, this, [this] {
        const Student *current = m_data.student(m_id);
        if (!current) {
            return;
        }
        AssignDialog dialog(m_data, current->isAssigned() ? current->getDormitoryId() : -1,
                            qs(current->getBlockName()), QString(), m_id, window());
        Overlay::exec(window(), dialog);
    });
    moves->addWidget(change);
    moves->addStretch();
    place->addLayout(moves);
    place->addStretch();

    auto *tabs = new QTabWidget;
    tabs->addTab(overview, tr("Overview"));
    tabs->addTab(housing, tr("Accommodation"));
    tabs->setCurrentIndex(m_tab);
    connect(tabs, &QTabWidget::currentChanged, this, [this](int index) { m_tab = index; });
    layout->addWidget(tabs, 1);
}

RoomPanel::RoomPanel(DataService &data, int dormitoryId, const QString &block,
                     const QString &room, QWidget *parent)
    : DrawerPanel(data, parent)
    , m_dormitoryId(dormitoryId)
    , m_block(block)
    , m_room(room)
{
    rebuild();
}

void RoomPanel::fill(QVBoxLayout *layout)
{
    const Room *room = m_data.room(m_dormitoryId, m_block, m_room);
    if (!room) {
        emit closeRequested();
        return;
    }
    const RoomState state = DataService::roomState(*room);

    auto *titles = new QVBoxLayout;
    titles->setSpacing(4);
    titles->addWidget(ui::label(tr("Room %1").arg(m_room), "h2"));
    titles->addWidget(ui::label(tr("%1 · Block %2 · Floor %3")
                                    .arg(m_data.dormitoryName(m_dormitoryId), m_block)
                                    .arg(room->getFloor()), "muted"));
    titles->addWidget(ui::badge(DataService::roomStateName(state),
                                state == RoomState::Available ? "success"
                                : state == RoomState::AlmostFull ? "warning"
                                : state == RoomState::Full ? "danger" : "neutral"), 0, Qt::AlignLeft);
    layout->addLayout(header(titles, this));

    QFrame *usage = ui::card();
    auto *usageLayout = new QVBoxLayout(usage);
    usageLayout->setContentsMargins(16, 16, 16, 16);
    usageLayout->addWidget(ui::label(tr("%1 of %2 beds used").arg(room->getOccupiedBeds())
                                         .arg(room->getCapacity()), "h3"));
    usageLayout->addWidget(ui::bar(room->getOccupancyRate(),
                                   state == RoomState::Full ? "full"
                                   : state == RoomState::AlmostFull ? "almost" : ""));
    layout->addWidget(usage);

    if (state == RoomState::Full || state == RoomState::Maintenance) {
        auto *banner = new QFrame;
        banner->setObjectName(QStringLiteral("banner"));
        banner->setProperty("tone", "warning");
        auto *bannerLayout = new QVBoxLayout(banner);
        QLabel *text = ui::label(state == RoomState::Full
            ? tr("This room is full. Remove a student before assigning another one.")
            : tr("This room is closed for repairs."));
        text->setWordWrap(true);
        bannerLayout->addWidget(text);
        layout->addWidget(banner);
    }

    layout->addWidget(ui::label(tr("Occupants"), "h3"));
    for (int bed = 1; bed <= room->getCapacity(); ++bed) {
        if (const Student *occupant = m_data.occupantOfBed(*room, bed)) {
            const long long id = occupant->getStudentId();
            auto *names = new QVBoxLayout;
            names->setSpacing(0);
            names->addWidget(ui::label(DataService::displayName(*occupant), "medium"));
            names->addWidget(ui::label(QString::number(id), "monoMuted"));
            QToolButton *remove = ui::iconButton("x", theme::Danger, tr("Remove from room"), 16);
            connect(remove, &QToolButton::clicked, this, [this, id] { m_data.unassign(id); });
            auto *row = new QHBoxLayout;
            row->setSpacing(12);
            row->addWidget(new Avatar(*occupant, 36));
            row->addLayout(names, 1);
            row->addWidget(ui::label(tr("Bed %1").arg(bed), "small"));
            row->addWidget(remove);
            layout->addLayout(row);
            layout->addWidget(ui::divider());
        } else if (state != RoomState::Maintenance) {
            auto *empty = new QFrame;
            empty->setObjectName(QStringLiteral("emptyBed"));
            auto *row = new QHBoxLayout(empty);
            row->addWidget(ui::label(tr("Bed %1 — empty").arg(bed), "muted"));
            row->addStretch();
            QPushButton *assign = ui::link(tr("Assign student"));
            connect(assign, &QPushButton::clicked, this, [this] {
                AssignDialog dialog(m_data, m_dormitoryId, m_block, m_room, 0, window());
                Overlay::exec(window(), dialog);
            });
            row->addWidget(assign);
            layout->addWidget(empty);
        }
    }
    layout->addStretch();

    auto *footer = new QHBoxLayout;
    if (room->isEmpty()) {
        const bool closed = room->isUnderMaintenance();
        QPushButton *toggle = ui::button(closed ? tr("Reopen room")
                                                : tr("Mark as under maintenance"), "ghost");
        connect(toggle, &QPushButton::clicked, this, [this, closed] {
            m_data.setMaintenance(m_dormitoryId, m_block, m_room, !closed);
        });
        footer->addWidget(toggle);
    }
    footer->addStretch();
    QPushButton *done = ui::button(tr("Close"), "secondary");
    connect(done, &QPushButton::clicked, this, &DrawerPanel::closeRequested);
    footer->addWidget(done);
    layout->addLayout(footer);
}
