#ifndef CARDTABLE_H
#define CARDTABLE_H

#include <QFrame>
#include <QList>

class ClickableFrame;
class QVBoxLayout;

// A table drawn as a card of rows, with proportional columns.
class CardTable : public QFrame
{
    Q_OBJECT

public:
    // headers: one widget per column (nullptr for an empty heading).
    CardTable(const QList<int> &stretches, const QList<QWidget *> &headers,
              QWidget *parent = nullptr);
    CardTable(const QList<int> &stretches, const QStringList &headers, QWidget *parent = nullptr);

    ClickableFrame *addRow(const QList<QWidget *> &cells, int height = 56);
    void addBody(QWidget *widget);   // full-width content, e.g. an empty state
    void addFooter(QWidget *widget); // e.g. pagination

private:
    void build(const QList<QWidget *> &headers);
    void fillRow(QWidget *row, const QList<QWidget *> &cells);

    QList<int> m_stretches;
    QVBoxLayout *m_layout;
};

#endif // CARDTABLE_H
