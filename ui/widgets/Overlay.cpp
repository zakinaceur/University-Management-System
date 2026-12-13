#include "widgets/Overlay.h"

#include <QDialog>
#include <QFrame>
#include <QKeyEvent>
#include <QPainter>
#include <QScrollArea>
#include <QVBoxLayout>

#include "Theme.h"

Overlay::Overlay(QWidget *window)
    : QWidget(window)
{
    window->installEventFilter(this);
    setGeometry(window->rect());
    setFocusPolicy(Qt::StrongFocus);
    show();
    raise();
}

void Overlay::setPanel(QWidget *content)
{
    delete m_panel;
    m_panel = new QFrame(this);
    m_panel->setObjectName(QStringLiteral("panel"));
    auto *layout = new QVBoxLayout(m_panel);
    layout->setContentsMargins(1, 0, 0, 0);
    layout->addWidget(content);
    m_dismissable = true;
    placePanel();
    m_panel->show();
    setFocus();
}

void Overlay::placePanel()
{
    if (m_panel) {
        const int x = isRightToLeft() ? 0 : width() - theme::PanelWidth;
        m_panel->setGeometry(x, 0, theme::PanelWidth, height());
    }
}

void Overlay::closeOverlay()
{
    hide();
    deleteLater();
}

int Overlay::exec(QWidget *window, QDialog &dialog)
{
    Overlay dim(window);
    dialog.adjustSize();
    dialog.move(window->mapToGlobal(window->rect().center()) - dialog.rect().center());
    return dialog.exec();
}

void Overlay::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor(15, 23, 42, 102));
}

void Overlay::resizeEvent(QResizeEvent *)
{
    placePanel();
}

void Overlay::mousePressEvent(QMouseEvent *event)
{
    if (m_dismissable && !(m_panel && m_panel->geometry().contains(event->position().toPoint()))) {
        closeOverlay();
    }
}

void Overlay::keyPressEvent(QKeyEvent *event)
{
    if (m_dismissable && event->key() == Qt::Key_Escape) {
        closeOverlay();
        return;
    }
    QWidget::keyPressEvent(event);
}

bool Overlay::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == parentWidget() && event->type() == QEvent::Resize) {
        setGeometry(parentWidget()->rect());
    }
    return QWidget::eventFilter(watched, event);
}
