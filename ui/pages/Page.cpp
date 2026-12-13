#include "pages/Page.h"

#include <QLabel>
#include <QVBoxLayout>

#include "Theme.h"

Page::Page(const QString &title, QWidget *parent)
    : QWidget(parent)
    , m_title(title)
    , m_subtitle(new QLabel)
    , m_layout(new QVBoxLayout(this))
{
    auto *heading = new QLabel(title);
    heading->setProperty("role", "h1");
    m_subtitle->setProperty("role", "muted");

    auto *titles = new QVBoxLayout;
    titles->setSpacing(2);
    titles->addWidget(heading);
    titles->addWidget(m_subtitle);

    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(theme::CardGap);
    m_layout->addLayout(titles);
}

QString Page::title() const
{
    return m_title;
}

void Page::refresh()
{
}

void Page::setSubtitle(const QString &subtitle)
{
    m_subtitle->setText(subtitle);
}

QVBoxLayout *Page::contentLayout() const
{
    return m_layout;
}
