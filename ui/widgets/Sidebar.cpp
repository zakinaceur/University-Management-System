#include "widgets/Sidebar.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "Icons.h"
#include "Theme.h"

namespace
{
constexpr int IconGap = 8; // on top of the 4 px Qt leaves, matches the 12 px design gap

QIcon navIcon(const QString &name)
{
    QIcon icon;
    icon.addPixmap(icons::pixmap(name, theme::Ink600, theme::IconSize, IconGap),
                   QIcon::Normal, QIcon::Off);
    icon.addPixmap(icons::pixmap(name, theme::Primary700, theme::IconSize, IconGap),
                   QIcon::Normal, QIcon::On);
    return icon;
}

QWidget *wordmark()
{
    auto *box = new QWidget;
    auto *logo = new QFrame;
    logo->setObjectName(QStringLiteral("logo"));
    logo->setFixedSize(32, 32);

    auto *logoIcon = new QLabel;
    logoIcon->setPixmap(icons::pixmap(QStringLiteral("building"), theme::Surface, theme::IconSize));
    auto *logoLayout = new QHBoxLayout(logo);
    logoLayout->setContentsMargins(0, 0, 0, 0);
    logoLayout->addWidget(logoIcon, 0, Qt::AlignCenter);

    auto *name = new QLabel(QStringLiteral("UNIDORMS"));
    name->setProperty("role", "h3");

    auto *layout = new QHBoxLayout(box);
    layout->setContentsMargins(20, 0, 20, 20);
    layout->setSpacing(10);
    layout->addWidget(logo);
    layout->addWidget(name);
    layout->addStretch();
    return box;
}
}

Sidebar::Sidebar(QWidget *parent)
    : QFrame(parent)
    , m_group(new QButtonGroup(this))
{
    setObjectName(QStringLiteral("sidebar"));
    setFixedWidth(theme::SidebarWidth);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 20, 1, 20); // 1 px keeps items off the border
    layout->setSpacing(4);
    layout->addWidget(wordmark());

    const struct {
        PageId page;
        QString label;
        const char *icon;
    } items[] = {
        {PageId::Dashboard, tr("Dashboard"), "home"},
        {PageId::Students, tr("Students"), "users"},
        {PageId::Dormitories, tr("Dormitories"), "building"},
        {PageId::Rooms, tr("Rooms"), "door"},
        {PageId::Restaurant, tr("Restaurant"), "utensils"},
    };

    for (const auto &item : items) {
        auto *button = new QPushButton(navIcon(QString::fromLatin1(item.icon)), item.label);
        button->setObjectName(QStringLiteral("navItem"));
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);
        button->setIconSize(QSize(theme::IconSize + IconGap, theme::IconSize));
        m_group->addButton(button, static_cast<int>(item.page));
        layout->addWidget(button);
    }
    layout->addStretch();

    setCurrentPage(PageId::Dashboard);
    connect(m_group, &QButtonGroup::idClicked, this,
            [this](int id) { emit pageRequested(static_cast<PageId>(id)); });
}

void Sidebar::setCurrentPage(PageId page)
{
    if (auto *button = m_group->button(static_cast<int>(page))) {
        button->setChecked(true);
    }
}
