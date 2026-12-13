#include "widgets/Charts.h"

#include <QPainter>

#include "Theme.h"

DonutChart::DonutChart(const QList<ChartItem> &items, const QString &caption, QWidget *parent)
    : QWidget(parent)
    , m_items(items)
    , m_caption(caption)
{
    setFixedSize(160, 160);
}

void DonutChart::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    double total = 0;
    for (const ChartItem &item : m_items) {
        total += item.value;
    }

    const QRectF ring = QRectF(rect()).adjusted(10, 10, -10, -10);
    int angle = 90 * 16;
    for (const ChartItem &item : m_items) {
        const int span = total > 0 ? -qRound(item.value / total * 360 * 16) : 0;
        painter.setPen(QPen(item.color, 20, Qt::SolidLine, Qt::FlatCap));
        painter.drawArc(ring, angle, span);
        angle += span;
    }

    QFont big = font();
    big.setPixelSize(24);
    big.setWeight(QFont::DemiBold);
    painter.setFont(big);
    painter.setPen(theme::Ink900);
    painter.drawText(rect().adjusted(0, 0, 0, -18), Qt::AlignCenter, QString::number(total));

    QFont small = font();
    small.setPixelSize(12);
    painter.setFont(small);
    painter.setPen(theme::Ink600);
    painter.drawText(rect().adjusted(0, 32, 0, 0), Qt::AlignCenter, m_caption);
}

ColumnChart::ColumnChart(const QList<ChartItem> &items, QWidget *parent)
    : QWidget(parent)
    , m_items(items)
{
    setMinimumHeight(280);
}

void ColumnChart::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    if (m_items.isEmpty()) {
        return;
    }
    double highest = 1;
    for (const ChartItem &item : m_items) {
        highest = qMax(highest, item.value);
    }

    QFont small = font();
    small.setPixelSize(12);
    painter.setFont(small);

    const double slot = double(width()) / m_items.size();
    const double room = height() - 52; // value above, label below
    for (int i = 0; i < m_items.size(); ++i) {
        const ChartItem &item = m_items.at(i);
        const double tall = item.value / highest * room;
        const QRectF column(slot * i + slot / 2 - 20, 26 + room - tall, 40, tall);
        painter.setPen(Qt::NoPen);
        painter.setBrush(item.color);
        painter.drawRoundedRect(column, 4, 4);

        painter.setPen(theme::Ink900);
        painter.drawText(QRectF(slot * i, column.top() - 22, slot, 18), Qt::AlignCenter,
                         QString::number(item.value));
        painter.setPen(theme::Ink600);
        painter.drawText(QRectF(slot * i, height() - 18, slot, 18), Qt::AlignCenter, item.label);
    }
}
