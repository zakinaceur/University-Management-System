#include "widgets/Controls.h"

#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLocale>
#include <QProgressBar>
#include <QPushButton>
#include <QStyle>
#include <QToolButton>
#include <QVBoxLayout>

#include "Icons.h"
#include "Theme.h"

ClickableFrame::ClickableFrame(const QString &objectName, QWidget *parent)
    : QFrame(parent)
{
    setObjectName(objectName);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::TabFocus);
}

void ClickableFrame::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && rect().contains(event->position().toPoint())) {
        emit clicked();
    }
}

void ClickableFrame::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter
        || event->key() == Qt::Key_Space) {
        emit clicked();
        return;
    }
    QFrame::keyPressEvent(event);
}

namespace ui
{
QLabel *label(const QString &text, const char *role)
{
    auto *result = new QLabel(text);
    result->setTextFormat(Qt::PlainText);
    if (role) {
        result->setProperty("role", role);
    }
    return result;
}

QPushButton *button(const QString &text, const char *variant, const QString &icon, bool small)
{
    auto *result = new QPushButton(text);
    result->setProperty("variant", variant);
    if (small) {
        result->setProperty("size", "small");
    }
    if (!icon.isEmpty()) {
        const QByteArray kind(variant);
        const QColor color = kind == "primary" || kind == "destructive" ? theme::Surface
                             : kind == "ghost" ? theme::Primary700 : theme::Ink900;
        result->setIcon(QIcon(icons::pixmap(icon, color, 16)));
    }
    result->setCursor(Qt::PointingHandCursor);
    result->setAutoDefault(false);
    return result;
}

QPushButton *link(const QString &text)
{
    auto *result = new QPushButton(text);
    result->setObjectName(QStringLiteral("link"));
    result->setCursor(Qt::PointingHandCursor);
    result->setAutoDefault(false);
    return result;
}

QToolButton *iconButton(const QString &icon, const QColor &color, const QString &tip, int size)
{
    auto *result = new QToolButton;
    result->setObjectName(QStringLiteral("plainButton"));
    result->setIcon(QIcon(icons::pixmap(icon, color, size)));
    result->setIconSize(QSize(size, size));
    result->setToolTip(tip);
    result->setAccessibleName(tip);
    result->setCursor(Qt::PointingHandCursor);
    return result;
}

QFrame *card()
{
    auto *frame = new QFrame;
    frame->setObjectName(QStringLiteral("card"));
    return frame;
}

QFrame *divider()
{
    auto *line = new QFrame;
    line->setObjectName(QStringLiteral("divider"));
    return line;
}

QLabel *badge(const QString &text, const QString &tone)
{
    const QColor dot = tone == "success" ? theme::Success : tone == "warning" ? theme::Warning
                       : tone == "danger" ? theme::Danger : tone == "info" ? theme::Info
                                                                           : theme::Ink600;
    auto *result = new QLabel(QStringLiteral("<span style='color:%1'>●</span>&nbsp; %2")
                                  .arg(dot.name(), text.toHtmlEscaped()));
    result->setTextFormat(Qt::RichText);
    result->setObjectName(QStringLiteral("badge"));
    result->setProperty("tone", tone);
    result->setFixedHeight(24);
    result->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    return result;
}

QFrame *statCard(const QString &title, const QString &value, const QString &context,
                 const QString &icon)
{
    QFrame *frame = card();

    auto *box = new QFrame;
    box->setObjectName(QStringLiteral("iconBox"));
    box->setFixedSize(36, 36);
    auto *picture = new QLabel;
    picture->setPixmap(icons::pixmap(icon, theme::Primary700, theme::IconSize));
    auto *boxLayout = new QHBoxLayout(box);
    boxLayout->setContentsMargins(0, 0, 0, 0);
    boxLayout->addWidget(picture, 0, Qt::AlignCenter);

    auto *top = new QHBoxLayout;
    top->addWidget(label(title, "muted"));
    top->addStretch();
    top->addWidget(box);

    auto *layout = new QVBoxLayout(frame);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(8);
    layout->addLayout(top);
    layout->addWidget(label(value, "display"));
    layout->addWidget(label(context, "small"));
    return frame;
}

QProgressBar *bar(double rate, const QString &level)
{
    auto *result = new QProgressBar;
    result->setRange(0, 100);
    result->setValue(qRound(qBound(0.0, rate, 1.0) * 100));
    result->setTextVisible(false);
    result->setProperty("level", level);
    return result;
}

QWidget *emptyState(const QString &icon, const QString &title, const QString &helper,
                    const QString &action, const std::function<void()> &onAction)
{
    auto *box = new QWidget;
    auto *layout = new QVBoxLayout(box);
    layout->setContentsMargins(32, 48, 32, 48);
    layout->setSpacing(12);
    layout->setAlignment(Qt::AlignCenter);

    auto *picture = new QLabel;
    picture->setPixmap(icons::pixmap(icon, theme::Primary700, 40));
    layout->addWidget(picture, 0, Qt::AlignHCenter);
    layout->addWidget(label(title, "h3"), 0, Qt::AlignHCenter);
    layout->addWidget(label(helper, "muted"), 0, Qt::AlignHCenter);
    if (!action.isEmpty()) {
        QPushButton *go = button(action, "primary");
        QObject::connect(go, &QPushButton::clicked, box, [onAction] { onAction(); });
        layout->addWidget(go, 0, Qt::AlignHCenter);
    }
    return box;
}

QWidget *detailRow(const QString &name, const QString &value, bool mono)
{
    auto *box = new QWidget;
    auto *row = new QHBoxLayout;
    row->setContentsMargins(0, 12, 0, 12);
    row->addWidget(label(name, "muted"));
    row->addStretch();
    row->addWidget(label(value, mono ? "mono" : "medium"));

    auto *layout = new QVBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addLayout(row);
    layout->addWidget(divider());
    return box;
}

void setFlag(QWidget *widget, const char *property, const QVariant &value)
{
    widget->setProperty(property, value);
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
}

QWidget *pager(int page, int pages, const std::function<void(int)> &onPick)
{
    auto *box = new QWidget;
    box->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed); // don't stretch the buttons
    auto *layout = new QHBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    auto add = [&](const QString &text, int target, bool current) {
        QPushButton *choice = button(text, current ? "primary" : "secondary", QString(), true);
        choice->setEnabled(target >= 0 && target < pages);
        QObject::connect(choice, &QPushButton::clicked, box, [onPick, target] { onPick(target); });
        layout->addWidget(choice);
    };

    add(QStringLiteral("‹"), page - 1, false);
    int previous = -1;
    for (int i = 0; i < pages; ++i) {
        // First, last and the neighbours of the current page.
        if (i != 0 && i != pages - 1 && qAbs(i - page) > 1) {
            continue;
        }
        if (i - previous > 1) {
            layout->addWidget(label(QStringLiteral("…"), "small"));
        }
        add(QString::number(i + 1), i, i == page);
        previous = i;
    }
    add(QStringLiteral("›"), page + 1, false);
    return box;
}

void clear(QLayout *layout)
{
    while (QLayoutItem *item = layout->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            // Deferred: the widget may be the one whose signal got us here.
            widget->hide();
            widget->setParent(nullptr);
            widget->deleteLater();
        } else if (QLayout *child = item->layout()) {
            clear(child);
        }
        delete item;
    }
}

QString ordinal(int year)
{
    switch (year) {
    case 1: return QObject::tr("1st");
    case 2: return QObject::tr("2nd");
    case 3: return QObject::tr("3rd");
    case 4: return QObject::tr("4th");
    default: return QObject::tr("%1th").arg(year);
    }
}

QString mealName(int meal)
{
    return meal == 0 ? QObject::tr("Breakfast") : meal == 1 ? QObject::tr("Lunch")
                                                            : QObject::tr("Dinner");
}

QString dayName(int day)
{
    QString name = QLocale().dayName(day + 1);
    if (!name.isEmpty()) {
        name[0] = name.at(0).toUpper(); // French writes days in lower case
    }
    return name;
}

QString genderName(const QString &stored)
{
    return stored == "Female" ? QObject::tr("Female")
           : stored == "Male" ? QObject::tr("Male") : stored;
}

QString nationalityName(const QString &stored)
{
    return stored == "Algerian" ? QObject::tr("Algerian") : stored;
}
}
