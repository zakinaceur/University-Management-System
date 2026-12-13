#ifndef CHARTS_H
#define CHARTS_H

#include <QList>
#include <QWidget>

// One value of a chart.
struct ChartItem {
    QString label;
    double value = 0;
    QColor color;
};

// Ring with the total in the middle.
class DonutChart : public QWidget
{
    Q_OBJECT

public:
    DonutChart(const QList<ChartItem> &items, const QString &caption, QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QList<ChartItem> m_items;
    QString m_caption;
};

// Vertical columns with the value written above each one.
class ColumnChart : public QWidget
{
    Q_OBJECT

public:
    explicit ColumnChart(const QList<ChartItem> &items, QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QList<ChartItem> m_items;
};

#endif // CHARTS_H
