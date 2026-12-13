#include "widgets/Avatar.h"

#include <QHBoxLayout>
#include <QPainter>

#include "Student.h"
#include "Theme.h"

Avatar::Avatar(const Student &student, int size, QWidget *parent)
    : QWidget(parent)
    , m_initials(initials(student))
{
    const QColor colours[] = {theme::Primary700, theme::Warning, theme::Info, theme::Success,
                              theme::Ink600};
    m_color = colours[student.getStudentId() % 5];
    setFixedSize(size, size);
}

QString Avatar::initials(const Student &student)
{
    const QString first = QString::fromStdString(student.getFirstName());
    const QString family = QString::fromStdString(student.getFamilyName());
    return (first.left(1) + family.left(1)).toUpper();
}

void Avatar::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(m_color);
    painter.setPen(QPen(theme::Surface, 2));
    painter.drawEllipse(rect().adjusted(1, 1, -1, -1));

    QFont text = font();
    text.setPixelSize(width() > 40 ? 18 : 12);
    text.setWeight(QFont::Medium);
    painter.setFont(text);
    painter.setPen(theme::Surface);
    painter.drawText(rect(), Qt::AlignCenter, m_initials);
}

namespace ui
{
QWidget *avatarStack(const QList<const Student *> &students)
{
    auto *box = new QWidget;
    // Placed by hand: the circles overlap, which layouts do not do.
    const int count = qMin(int(students.size()), 3);
    for (int i = 0; i < count; ++i) {
        (new Avatar(*students.at(i), 34, box))->move(i * 28, 0);
    }
    box->setFixedSize(count > 0 ? 34 + (count - 1) * 28 : 0, 34);
    return box;
}
}
