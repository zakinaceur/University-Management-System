#include "pages/DashboardPage.h"

#include <QDateTime>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>

#include "Theme.h"
#include "dialogs/StudentDialog.h"
#include "pages/DormitoryForms.h"
#include "services/DataService.h"
#include "widgets/Charts.h"
#include "widgets/Controls.h"

namespace
{
QString qs(const std::string &text) { return QString::fromStdString(text); }

constexpr int DormitoriesShown = 6; // bars per page of the occupancy card

QVBoxLayout *titledCard(QFrame *card, const QString &title)
{
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(8);
    layout->addWidget(ui::label(title, "h2"));
    return layout;
}

QString ago(qint64 time)
{
    const qint64 seconds = QDateTime::currentSecsSinceEpoch() - time;
    if (seconds < 60) {
        return QObject::tr("Just now");
    }
    if (seconds < 3600) {
        return QObject::tr("%1 min ago").arg(seconds / 60);
    }
    if (seconds < 86400) {
        return QObject::tr("%1 h ago").arg(seconds / 3600);
    }
    return seconds < 2 * 86400 ? QObject::tr("Yesterday")
                               : QObject::tr("%1 days ago").arg(seconds / 86400);
}
}

DashboardPage::DashboardPage(DataService &data, QWidget *parent)
    : Page(data, tr("Dashboard"), parent)
{
}

void DashboardPage::refresh()
{
    clearPage();
    setHeading(tr("Dashboard"),
               ui::dayName(QDate::currentDate().dayOfWeek() - 1) + QStringLiteral(", ")
                   + QDate::currentDate().toString(QStringLiteral("dd/MM/yyyy")));
    const University &university = m_data.university();

    int withoutRoom = 0;
    for (const Student &student : university.getStudents()) {
        withoutRoom += student.isAssigned() ? 0 : 1;
    }
    const auto history = university.getMealHistory().find(
        QDate::currentDate().toString(Qt::ISODate).toStdString());
    int meals = 0;
    if (history != university.getMealHistory().end()) {
        meals = history->second[0] + history->second[1] + history->second[2];
    }

    auto *stats = new QHBoxLayout;
    stats->setSpacing(theme::CardGap);
    const QLocale numbers;
    stats->addWidget(ui::statCard(tr("Total students"),
                                  numbers.toString(university.getStudentCount()),
                                  tr("%1 without a room").arg(withoutRoom), "users"), 1);
    stats->addWidget(ui::statCard(tr("Occupancy"),
                                  tr("%1%").arg(qRound(university.getOccupancyRate() * 100)),
                                  tr("%1 of %2 beds used").arg(university.getOccupiedBeds())
                                      .arg(university.getTotalCapacity()), "building"), 1);
    stats->addWidget(ui::statCard(tr("Available beds"),
                                  numbers.toString(university.getAvailableBeds()),
                                  tr("Across %1 dormitories").arg(university.getDormitoryCount()),
                                  "door"), 1);
    stats->addWidget(ui::statCard(tr("Meals served today"), numbers.toString(meals),
                                  tr("Sample data"), "utensils"), 1);
    body()->addLayout(stats);

    QFrame *occupancy = ui::card();
    QVBoxLayout *bars = titledCard(occupancy, tr("Occupancy by dormitory"));
    int full = 0;
    int free = 0;
    int closed = 0;
    const int pages = qMax(1, (university.getDormitoryCount() + DormitoriesShown - 1)
                                  / DormitoriesShown);
    m_dormitoryPage = qBound(0, m_dormitoryPage, pages - 1);
    int index = -1;
    for (const Dormitory &dormitory : university.getDormitories()) {
        const double rate = dormitory.getOccupancyRate();
        auto *row = new QHBoxLayout;
        row->setSpacing(16);
        QLabel *name = ui::label(qs(dormitory.getName()), "muted");
        name->setFixedWidth(100);
        QLabel *percent = ui::label(tr("%1%").arg(qRound(rate * 100)), "strong");
        percent->setFixedWidth(40);
        row->addWidget(name);
        row->addWidget(ui::bar(rate, rate >= 0.9 ? "almost" : ""), 1);
        row->addWidget(percent);
        if (++index / DormitoriesShown == m_dormitoryPage) {
            bars->addLayout(row);
        } else {
            ui::clear(row);
            delete row;
        }
        for (const Block &block : dormitory.getBlocks()) {
            for (const Room &room : block.getRooms()) {
                closed += room.isUnderMaintenance() ? 1 : 0;
                full += !room.isUnderMaintenance() && room.isFull() ? 1 : 0;
                free += !room.isUnderMaintenance() && !room.isFull() ? 1 : 0;
            }
        }
    }
    bars->addStretch();
    if (pages > 1) {
        bars->addWidget(ui::pager(m_dormitoryPage, pages,
                                  [this](int target) {
                                      m_dormitoryPage = target;
                                      refresh();
                                  }),
                        0, Qt::AlignHCenter);
    }

    QFrame *status = ui::card();
    QVBoxLayout *ring = titledCard(status, tr("Room status"));
    const QList<ChartItem> slices{{tr("Occupied"), double(full), theme::Primary700},
                                  {tr("Available"), double(free), theme::Success},
                                  {tr("Maintenance"), double(closed), theme::Ink400}};
    auto *legend = new QVBoxLayout;
    legend->setSpacing(12);
    legend->addStretch();
    for (const ChartItem &slice : slices) {
        auto *line = new QLabel(QStringLiteral("<span style='color:%1'>●</span>&nbsp; %2 &nbsp;"
                                               "<b>%3</b>")
                                    .arg(slice.color.name(), slice.label)
                                    .arg(slice.value));
        legend->addWidget(line);
    }
    legend->addStretch();
    auto *donutRow = new QHBoxLayout;
    donutRow->setSpacing(32);
    donutRow->addWidget(new DonutChart(slices, tr("rooms")));
    donutRow->addLayout(legend);
    donutRow->addStretch();
    ring->addLayout(donutRow);
    ring->addStretch();

    auto *charts = new QHBoxLayout;
    charts->setSpacing(theme::CardGap);
    charts->addWidget(occupancy, 650);
    charts->addWidget(status, 426);
    body()->addLayout(charts);

    QFrame *recent = ui::card();
    QVBoxLayout *feed = titledCard(recent, tr("Recent activity"));
    feed->setSpacing(0);
    const auto &activities = university.getActivities();
    for (std::size_t i = 0; i < activities.size() && i < 4; ++i) {
        auto *row = new QHBoxLayout;
        row->setContentsMargins(0, 7, 0, 7);
        auto *dot = new QLabel(QStringLiteral("<span style='color:%1'>●</span>")
                                   .arg(theme::Primary700.name()));
        row->addWidget(dot);
        row->addSpacing(8);
        row->addWidget(ui::label(DataService::activityText(activities[i].text)), 1);
        row->addWidget(ui::label(ago(activities[i].time), "small"));
        feed->addLayout(row);
        feed->addWidget(ui::divider());
    }
    feed->addStretch();

    QFrame *quick = ui::card();
    QVBoxLayout *shortcuts = titledCard(quick, tr("Quick actions"));
    QPushButton *student = ui::button(tr("Add student"), "primary", "plus");
    QPushButton *dormitory = ui::button(tr("Add dormitory"), "secondary", "plus");
    QPushButton *menu = ui::button(tr("Edit today’s menu"), "secondary");
    shortcuts->addWidget(student);
    shortcuts->addWidget(dormitory);
    shortcuts->addWidget(menu);
    shortcuts->addStretch();
    connect(student, &QPushButton::clicked, this,
            [this] { StudentDialog::open(window(), m_data); });
    connect(dormitory, &QPushButton::clicked, this,
            [this] { forms::addDormitory(window(), m_data); });
    connect(menu, &QPushButton::clicked, this,
            [this] { emit pageRequested(PageId::Restaurant); });

    auto *bottom = new QHBoxLayout;
    bottom->setSpacing(theme::CardGap);
    bottom->addWidget(recent, 750);
    bottom->addWidget(quick, 326);
    body()->addLayout(bottom);
}
