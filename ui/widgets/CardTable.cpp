#include "widgets/CardTable.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "widgets/Controls.h"

namespace
{
QList<QWidget *> headerLabels(const QStringList &titles)
{
    QList<QWidget *> labels;
    for (const QString &title : titles) {
        labels.append(ui::label(title, "small"));
    }
    return labels;
}
}

CardTable::CardTable(const QList<int> &stretches, const QList<QWidget *> &headers, QWidget *parent)
    : QFrame(parent)
    , m_stretches(stretches)
    , m_layout(new QVBoxLayout(this))
{
    build(headers);
}

CardTable::CardTable(const QList<int> &stretches, const QStringList &headers, QWidget *parent)
    : CardTable(stretches, headerLabels(headers), parent)
{
}

void CardTable::build(const QList<QWidget *> &headers)
{
    setObjectName(QStringLiteral("card"));
    m_layout->setContentsMargins(1, 1, 1, 1);
    m_layout->setSpacing(0);

    auto *header = new QFrame;
    header->setObjectName(QStringLiteral("tableHeader"));
    header->setFixedHeight(44);
    fillRow(header, headers);
    m_layout->addWidget(header);
}

void CardTable::fillRow(QWidget *row, const QList<QWidget *> &cells)
{
    auto *layout = new QHBoxLayout(row);
    layout->setContentsMargins(16, 0, 16, 0);
    layout->setSpacing(12);
    for (int i = 0; i < m_stretches.size(); ++i) {
        // Every cell sits in a box with no width of its own, so that the
        // columns line up across rows whatever they contain.
        auto *box = new QWidget;
        box->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        auto *inside = new QHBoxLayout(box);
        inside->setContentsMargins(0, 0, 0, 0);
        if (i < cells.size() && cells.at(i)) {
            inside->addWidget(cells.at(i), 0, Qt::AlignVCenter);
        }
        if (!cells.value(i) || !(cells.at(i)->sizePolicy().horizontalPolicy() & QSizePolicy::ExpandFlag)) {
            inside->addStretch();
        }
        layout->addWidget(box, m_stretches.at(i));
    }
}

ClickableFrame *CardTable::addRow(const QList<QWidget *> &cells, int height)
{
    auto *row = new ClickableFrame(QStringLiteral("tableRow"));
    row->setFixedHeight(height);
    fillRow(row, cells);
    m_layout->addWidget(row);
    return row;
}

void CardTable::addBody(QWidget *widget)
{
    m_layout->addWidget(widget);
}

void CardTable::addFooter(QWidget *widget)
{
    auto *footer = new QFrame;
    footer->setObjectName(QStringLiteral("tableFooter"));
    auto *layout = new QHBoxLayout(footer);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->addWidget(widget);
    m_layout->addWidget(footer);
}
