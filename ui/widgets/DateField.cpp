#include "widgets/DateField.h"

#include <QCalendarWidget>
#include <QKeyEvent>
#include <QTimer>

namespace
{
const QDate Empty(1900, 1, 1);
}

DateField::DateField(QWidget *parent)
    : QDateEdit(parent)
{
    setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    setCalendarPopup(true);
    setDateRange(Empty, QDate::currentDate());
    // Shown instead of the minimum date.
    setSpecialValueText(tr("DD/MM/YYYY"));
    setDate(Empty);
    setLayoutDirection(Qt::LeftToRight); // dates read the same in every language
    calendarWidget()->setLocale(QLocale());
    calendarWidget()->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    // Full day names don't fit the popup in every language.
    calendarWidget()->setHorizontalHeaderFormat(QCalendarWidget::SingleLetterDayNames);
    calendarWidget()->installEventFilter(this);
}

bool DateField::isEmpty() const
{
    return date() == Empty;
}

QString DateField::text() const
{
    return isEmpty() ? QString() : date().toString(QStringLiteral("dd/MM/yyyy"));
}

// Where a student's date of birth most likely is.
QDate DateField::suggested() const
{
    return QDate(QDate::currentDate().year() - 19, 1, 1);
}

void DateField::start()
{
    setDate(suggested());
    setSelectedSection(QDateTimeEdit::DaySection);
}

void DateField::stepBy(int steps)
{
    if (isEmpty()) {
        start();
        return;
    }
    QDateEdit::stepBy(steps);
}

void DateField::keyPressEvent(QKeyEvent *event)
{
    if (isEmpty() && !event->text().isEmpty() && event->text().at(0).isDigit()) {
        start();
    }
    QDateEdit::keyPressEvent(event);
}

// An empty field would open the calendar in 1900.
bool DateField::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == calendarWidget() && event->type() == QEvent::Show && isEmpty()) {
        QTimer::singleShot(0, this, [this] {
            calendarWidget()->setCurrentPage(suggested().year(), suggested().month());
        });
    }
    return QDateEdit::eventFilter(watched, event);
}
