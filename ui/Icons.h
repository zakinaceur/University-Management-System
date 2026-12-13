#ifndef ICONS_H
#define ICONS_H

#include <QColor>
#include <QPixmap>
#include <QString>

namespace icons
{
// Renders :/icons/<name>.svg at size x size with "currentColor" replaced by
// color. trailingSpace adds transparent pixels on the right, which is the only
// way to widen the icon-to-text gap of a styled QPushButton.
QPixmap pixmap(const QString &name, const QColor &color, int size, int trailingSpace = 0);
}

#endif // ICONS_H
