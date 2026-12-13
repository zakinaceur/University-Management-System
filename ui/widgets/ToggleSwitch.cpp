#include "widgets/ToggleSwitch.h"

#include <QPainter>

#include "Theme.h"

ToggleSwitch::ToggleSwitch(QWidget *parent)
    : QAbstractButton(parent)
{
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    setFixedSize(sizeHint());
}

QSize ToggleSwitch::sizeHint() const
{
    return {36, 20};
}

void ToggleSwitch::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(isChecked() ? theme::Primary700 : theme::Ink400);
    painter.drawRoundedRect(rect(), 10, 10);
    painter.setBrush(theme::Surface);
    painter.drawEllipse(isChecked() != isRightToLeft() ? 18 : 2, 2, 16, 16);
}
