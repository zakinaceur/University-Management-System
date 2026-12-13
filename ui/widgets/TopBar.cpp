#include "widgets/TopBar.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QToolButton>

#include "Icons.h"
#include "Language.h"
#include "Theme.h"

namespace
{
constexpr int SideWidth = 280;

QToolButton *iconButton(const QString &icon, int size, const QString &tip)
{
    auto *button = new QToolButton;
    button->setObjectName(QStringLiteral("iconButton"));
    button->setIcon(QIcon(icons::pixmap(icon, theme::Ink600, size)));
    button->setIconSize(QSize(size, size));
    button->setFixedSize(size + 8, size + 8);
    button->setToolTip(tip);
    button->setAccessibleName(tip);
    button->setCursor(Qt::PointingHandCursor);
    return button;
}
}

TopBar::TopBar(QWidget *parent)
    : QFrame(parent)
    , m_title(new QLabel)
    , m_search(new QLineEdit)
    , m_avatar(new QToolButton)
    , m_notifications(new QMenu(this))
{
    setObjectName(QStringLiteral("topBar"));
    setFixedHeight(theme::TopBarHeight);

    m_title->setProperty("role", "h3");
    m_title->setFixedWidth(SideWidth);

    m_search->setObjectName(QStringLiteral("globalSearch"));
    m_search->setFixedSize(400, theme::ControlHeight);
    m_search->setPlaceholderText(tr("Search students, rooms…"));
    m_search->addAction(QIcon(icons::pixmap(QStringLiteral("search"), theme::Ink400, 18)),
                        QLineEdit::LeadingPosition);
    connect(m_search, &QLineEdit::returnPressed, this,
            [this] { emit searchSubmitted(m_search->text().trimmed()); });
    m_search->setToolTip(tr("Press Enter to search"));

    auto *menu = new QMenu(this);
    m_logout = menu->addAction(tr("Log out"));

    m_avatar->setObjectName(QStringLiteral("avatar"));
    m_avatar->setFixedSize(36, 36);
    m_avatar->setCursor(Qt::PointingHandCursor);
    m_avatar->setAccessibleName(tr("Account menu"));
    m_avatar->setMenu(menu);
    m_avatar->setPopupMode(QToolButton::InstantPopup);
    setUserInitials(QStringLiteral("AD"));

    auto *chevron = iconButton(QStringLiteral("chevron"), 16, tr("Account menu"));
    connect(chevron, &QToolButton::clicked, m_avatar, &QToolButton::showMenu);

    auto *userArea = new QWidget;
    userArea->setFixedWidth(SideWidth);
    auto *userLayout = new QHBoxLayout(userArea);
    userLayout->setContentsMargins(0, 0, 0, 0);
    userLayout->setSpacing(12);
    userLayout->addStretch();
    auto *bell = iconButton(QStringLiteral("bell"), 24, tr("Notifications"));
    connect(bell, &QToolButton::clicked, this, [this, bell] {
        m_notifications->popup(bell->mapToGlobal(QPoint(0, bell->height())));
    });
    auto *language = new QComboBox;
    language->setObjectName(QStringLiteral("language"));
    language->setAccessibleName(tr("Language"));
    language->setToolTip(tr("Language"));
    lang::fill(language);
    connect(language, &QComboBox::currentIndexChanged, this,
            [this, language] { emit languageChosen(language->currentData().toString()); });
    userLayout->addWidget(language);
    userLayout->addWidget(bell);
    userLayout->addWidget(m_avatar);
    userLayout->addWidget(chevron);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(theme::PagePadding, 0, theme::PagePadding, 0);
    layout->setSpacing(0);
    layout->addWidget(m_title);
    layout->addStretch();
    layout->addWidget(m_search);
    layout->addStretch();
    layout->addWidget(userArea);
}

void TopBar::setTitle(const QString &title)
{
    m_title->setText(title);
}

void TopBar::setUserInitials(const QString &initials)
{
    m_avatar->setText(initials);
}

QAction *TopBar::logoutAction() const
{
    return m_logout;
}

QMenu *TopBar::notificationMenu() const
{
    return m_notifications;
}
