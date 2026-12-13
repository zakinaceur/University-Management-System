#include "widgets/Toast.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include "Icons.h"
#include "Theme.h"
#include "widgets/Controls.h"

namespace
{
constexpr int Width = 360;
constexpr int Margin = 24;
}

ToastStack::ToastStack(QWidget *window)
    : QWidget(window)
    , m_layout(new QVBoxLayout(this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(8);
    window->installEventFilter(this);
    hide();
}

void ToastStack::post(const QString &message, bool isError)
{
    auto *toast = new QFrame;
    toast->setObjectName(QStringLiteral("toast"));
    toast->setProperty("tone", isError ? "danger" : "success");

    auto *picture = new QLabel;
    picture->setPixmap(icons::pixmap(isError ? "alert" : "check",
                                     isError ? theme::Danger : theme::Success, 18));
    QLabel *text = ui::label(message);
    text->setWordWrap(true);
    QToolButton *close = ui::iconButton("x", theme::Ink600, tr("Dismiss"), 14);

    auto *layout = new QHBoxLayout(toast);
    layout->setContentsMargins(16, 10, 8, 10);
    layout->setSpacing(12);
    layout->addWidget(picture);
    layout->addWidget(text, 1);
    layout->addWidget(close);
    m_layout->addWidget(toast);

    auto remove = [this, toast] {
        m_layout->removeWidget(toast);
        toast->hide();
        toast->deleteLater();
        reposition();
    };
    connect(close, &QToolButton::clicked, toast, remove);
    if (!isError) {
        QTimer::singleShot(4000, toast, remove);
    }
    show();
    reposition();
}

void ToastStack::reposition()
{
    if (m_layout->count() == 0) {
        hide();
        return;
    }
    m_layout->activate();
    const int tall = m_layout->sizeHint().height();
    setGeometry(isRightToLeft() ? Margin : parentWidget()->width() - Width - Margin,
                parentWidget()->height() - tall - Margin, Width, tall);
    raise();
}

bool ToastStack::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == parentWidget() && event->type() == QEvent::Resize && !isHidden()) {
        reposition();
    }
    return QWidget::eventFilter(watched, event);
}
