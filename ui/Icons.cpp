#include "Icons.h"

#include <QFile>
#include <QGuiApplication>
#include <QPainter>
#include <QSvgRenderer>

namespace icons
{
QPixmap pixmap(const QString &name, const QColor &color, int size, int trailingSpace)
{
    QFile file(QStringLiteral(":/icons/%1.svg").arg(name));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    QByteArray svg = file.readAll();
    svg.replace("currentColor", color.name().toLatin1());

    QSvgRenderer renderer(svg);
    const qreal ratio = qMax(2.0, qGuiApp->devicePixelRatio());
    QPixmap result(QSize(size + trailingSpace, size) * ratio);
    result.setDevicePixelRatio(ratio);
    result.fill(Qt::transparent);

    QPainter painter(&result);
    painter.setRenderHint(QPainter::Antialiasing);
    renderer.render(&painter, QRectF(0, 0, size, size));
    return result;
}
}
