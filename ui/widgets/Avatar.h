#ifndef AVATAR_H
#define AVATAR_H

#include <QWidget>

class Student;

// Round badge with a student's initials; the colour follows the student ID.
class Avatar : public QWidget
{
    Q_OBJECT

public:
    Avatar(const Student &student, int size, QWidget *parent = nullptr);

    static QString initials(const Student &student);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_initials;
    QColor m_color;
};

namespace ui
{
// Up to three overlapping avatars.
QWidget *avatarStack(const QList<const Student *> &students);
}

#endif // AVATAR_H
