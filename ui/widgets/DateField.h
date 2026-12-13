#ifndef DATEFIELD_H
#define DATEFIELD_H

#include <QDateEdit>

// A date of birth field: type dd/MM/yyyy or pick from a calendar. It starts
// empty, so nobody saves a date they did not choose.
class DateField : public QDateEdit
{
    Q_OBJECT

public:
    explicit DateField(QWidget *parent = nullptr);

    bool isEmpty() const;
    QString text() const; // dd/MM/yyyy, or an empty string
    void stepBy(int steps) override;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QDate suggested() const;
    void start(); // leaves the empty state
};

#endif // DATEFIELD_H
