#include "pages/Page.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "Theme.h"
#include "widgets/Controls.h"

Page::Page(DataService &data, const QString &title, QWidget *parent)
    : QWidget(parent)
    , m_data(data)
    , m_title(title)
    , m_heading(ui::label(title, "h1"))
    , m_subtitle(ui::label(QString(), "muted"))
    , m_badge(new QHBoxLayout)
    , m_actions(new QHBoxLayout)
    , m_body(new QVBoxLayout)
{
    auto *headingRow = new QHBoxLayout;
    headingRow->setSpacing(12);
    headingRow->addWidget(m_heading);
    headingRow->addLayout(m_badge);
    headingRow->addStretch();

    auto *titles = new QVBoxLayout;
    titles->setSpacing(2);
    titles->addLayout(headingRow);
    titles->addWidget(m_subtitle);

    m_actions->setSpacing(12);
    auto *header = new QHBoxLayout;
    header->addLayout(titles, 1);
    header->addLayout(m_actions);

    m_body->setSpacing(theme::CardGap);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(theme::CardGap);
    layout->addLayout(header);
    layout->addLayout(m_body);
    layout->addStretch();
}

QString Page::title() const
{
    return m_title;
}

void Page::setHeading(const QString &heading, const QString &subtitle, QWidget *badge)
{
    m_heading->setText(heading);
    m_subtitle->setText(subtitle);
    ui::clear(m_badge);
    if (badge) {
        m_badge->addWidget(badge);
    }
}

void Page::fillHeight()
{
    auto *column = static_cast<QVBoxLayout *>(layout());
    column->setStretchFactor(m_body, 1);
}

void Page::clearPage()
{
    ui::clear(m_actions);
    ui::clear(m_body);
}
