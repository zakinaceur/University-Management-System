#include "pages/RestaurantPage.h"

#include <QComboBox>
#include <QDate>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTime>
#include <QVBoxLayout>

#include "Theme.h"
#include "dialogs/Dialogs.h"
#include "pages/MealCard.h"
#include "services/DataService.h"
#include "widgets/CardTable.h"
#include "widgets/Charts.h"
#include "widgets/Controls.h"
#include "widgets/ToggleSwitch.h"

namespace
{
QString qs(const std::string &text) { return QString::fromStdString(text); }

QString join(const Meal &meal)
{
    QStringList items;
    for (const std::string &item : meal.items) {
        items.append(qs(item));
    }
    return items.join(QStringLiteral(", "));
}
}

RestaurantPage::RestaurantPage(DataService &data, QWidget *parent)
    : Page(data, tr("Restaurant"), parent)
{
}

void RestaurantPage::open(int dormitoryId)
{
    m_dormitory = dormitoryId;
}

void RestaurantPage::refresh()
{
    if (!m_data.dormitory(m_dormitory)) {
        const auto &all = m_data.university().getDormitories();
        m_dormitory = all.empty() ? 0 : all.front().getId();
    }
    const Dormitory *dormitory = m_data.dormitory(m_dormitory);
    if (m_editing) {
        if (m_published && dormitory) {
            m_published->setChecked(dormitory->getRestaurant().isPublished());
        }
        return;
    }
    clearPage();
    m_published = nullptr;
    setHeading(tr("Restaurant"), tr("One restaurant per dormitory"));
    if (!dormitory) {
        body()->addWidget(ui::emptyState("utensils", tr("No restaurant yet"),
                                         tr("Each dormitory comes with one.")));
        return;
    }

    auto *picker = new QComboBox;
    picker->setMinimumWidth(200);
    for (const Dormitory &item : m_data.university().getDormitories()) {
        picker->addItem(qs(item.getName()), item.getId());
    }
    picker->setCurrentIndex(picker->findData(m_dormitory));
    m_published = new ToggleSwitch;
    m_published->setChecked(dormitory->getRestaurant().isPublished());
    m_published->setAccessibleName(tr("Menu published"));
    QPushButton *publish = ui::button(tr("Publish menu"), "primary");
    actions()->addWidget(picker);
    actions()->addWidget(m_published);
    actions()->addWidget(ui::label(tr("Menu published")));
    actions()->addWidget(publish);
    connect(picker, &QComboBox::currentIndexChanged, this, [this, picker] {
        m_dormitory = picker->currentData().toInt();
        refresh();
    });
    connect(m_published, &ToggleSwitch::clicked, this,
            [this](bool on) { m_data.setPublished(m_dormitory, on); });
    connect(publish, &QPushButton::clicked, this,
            [this] { m_data.setPublished(m_dormitory, true); });

    auto *tabs = new QTabWidget;
    auto newTab = [tabs](const QString &name) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 20, 0, 0);
        layout->setSpacing(20);
        tabs->addTab(page, name);
        return layout;
    };
    buildToday(newTab(tr("Today")));
    buildWeek(newTab(tr("This week")));
    buildStatistics(newTab(tr("Statistics")));
    tabs->setCurrentIndex(m_tab);
    connect(tabs, &QTabWidget::currentChanged, this, [this](int index) {
        m_tab = index;
        refresh(); // the other tabs may show the same meals
    });
    body()->addWidget(tabs);
}

void RestaurantPage::buildToday(QVBoxLayout *layout)
{
    const Restaurant &restaurant = m_data.dormitory(m_dormitory)->getRestaurant();
    const int day = QDate::currentDate().dayOfWeek() - 1;

    auto *row = new QHBoxLayout;
    row->setSpacing(theme::CardGap);
    for (const MealType type : {MealType::Breakfast, MealType::Lunch, MealType::Dinner}) {
        auto *card = new MealCard(type, restaurant.getMenu().getMeal(day, type));
        connect(card, &MealCard::edited, this, [this, card, day, type] {
            m_editing = true;
            m_data.setMeal(m_dormitory, day, type, card->meal());
            refresh();
            m_editing = false;
        });
        row->addWidget(card, 1, Qt::AlignTop);
    }
    layout->addLayout(row);
    layout->addStretch();
}

void RestaurantPage::buildWeek(QVBoxLayout *layout)
{
    const Restaurant &restaurant = m_data.dormitory(m_dormitory)->getRestaurant();
    const QDate today = QDate::currentDate();
    const QDate sunday = today.addDays(-(today.dayOfWeek() % 7));

    auto *top = new QHBoxLayout;
    top->addWidget(ui::label(tr("Week of %1 – click a cell to edit")
                                 .arg(sunday.toString("dd/MM/yyyy")), "muted"));
    top->addStretch();
    QPushButton *copy = ui::button(tr("Copy from last week"), "secondary");
    top->addWidget(copy);
    layout->addLayout(top);
    connect(copy, &QPushButton::clicked, this, [this] {
        if (ConfirmDialog::ask(window(), tr("Copy last week’s menu?"),
                               tr("This replaces every meal of this week."), tr("Copy"), false)) {
            m_data.copyLastWeek(m_dormitory);
        }
    });

    auto *table = new CardTable({14, 32, 32, 32},
                                QStringList{tr("Day"), tr("Breakfast"), tr("Lunch"),
                                            tr("Dinner")});
    for (const int day : {6, 0, 1, 2, 3, 4, 5}) { // Sunday first
        QList<QWidget *> cells{ui::label(qs(RestaurantMenu::getDayName(day)), "strong")};
        for (const MealType type : {MealType::Breakfast, MealType::Lunch, MealType::Dinner}) {
            const QString text = join(restaurant.getMenu().getMeal(day, type));
            auto *cell = new QLineEdit(text);
            cell->setObjectName(QStringLiteral("cellEdit"));
            cell->setToolTip(text);
            cell->setCursorPosition(0);
            connect(cell, &QLineEdit::editingFinished, this, [this, cell, day, type] {
                if (!cell->isModified()) {
                    return;
                }
                cell->setModified(false);
                Meal meal = m_data.dormitory(m_dormitory)->getRestaurant().getMenu()
                                .getMeal(day, type);
                meal.items.clear();
                for (const QString &item : cell->text().split(',', Qt::SkipEmptyParts)) {
                    if (!item.trimmed().isEmpty()) {
                        meal.items.push_back(item.trimmed().toStdString());
                    }
                }
                cell->setToolTip(cell->text());
                m_editing = true;
                m_data.setMeal(m_dormitory, day, type, meal);
                refresh();
                m_editing = false;
            });
            cells.append(cell);
        }
        table->addRow(cells, 72);
    }
    layout->addWidget(table);
    layout->addStretch();
}

void RestaurantPage::buildStatistics(QVBoxLayout *layout)
{
    const auto &history = m_data.university().getMealHistory();
    const QDate today = QDate::currentDate();
    auto servedOn = [&history](const QDate &date) {
        const auto found = history.find(date.toString(Qt::ISODate).toStdString());
        return found == history.end() ? std::array<int, 3>{0, 0, 0} : found->second;
    };
    const std::array<int, 3> now = servedOn(today);

    QFrame *summary = ui::card();
    auto *left = new QVBoxLayout(summary);
    left->setContentsMargins(20, 20, 20, 20);
    left->setSpacing(4);
    left->addWidget(ui::label(tr("Meals served today"), "h2"));
    left->addWidget(ui::label(QString::number(now[0] + now[1] + now[2]), "display"));
    left->addWidget(ui::label(tr("All dormitories · sample data"), "small"));
    const QString names[3] = {tr("Breakfast"), tr("Lunch"), tr("Dinner")};
    for (int meal = 0; meal < 3; ++meal) {
        left->addWidget(ui::detailRow(names[meal], now[meal] > 0 ? QString::number(now[meal])
                                                                 : tr("Not served yet")));
    }
    left->addStretch();

    QList<ChartItem> columns;
    for (int back = 6; back >= 0; --back) {
        const QDate date = today.addDays(-back);
        const std::array<int, 3> served = servedOn(date);
        columns.append({QLocale::c().toString(date, QStringLiteral("ddd dd")),
                        double(served[0] + served[1] + served[2]),
                        back == 0 ? theme::Accent500 : theme::Primary700});
    }
    QFrame *week = ui::card();
    auto *right = new QVBoxLayout(week);
    right->setContentsMargins(20, 20, 20, 20);
    right->addWidget(ui::label(tr("Last 7 days"), "h2"));
    right->addWidget(new ColumnChart(columns));

    auto *row = new QHBoxLayout;
    row->setSpacing(theme::CardGap);
    row->addWidget(summary, 325);
    row->addWidget(week, 750);
    layout->addLayout(row);
    layout->addStretch();
}
