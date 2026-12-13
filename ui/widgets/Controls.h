#ifndef CONTROLS_H
#define CONTROLS_H

#include <QFrame>
#include <QProgressBar>
#include <QString>

#include <functional>

class QBoxLayout;
class QLabel;
class QLayout;
class QPushButton;
class QToolButton;

// A frame that behaves like a button (table rows, cards).
class ClickableFrame : public QFrame
{
    Q_OBJECT

public:
    explicit ClickableFrame(const QString &objectName, QWidget *parent = nullptr);

signals:
    void clicked();

protected:
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
};

// Small builders so every screen styles things the same way.
namespace ui
{
QLabel *label(const QString &text, const char *role = nullptr);
QPushButton *button(const QString &text, const char *variant, const QString &icon = QString(),
                    bool small = false);
QPushButton *link(const QString &text);
QToolButton *iconButton(const QString &icon, const QColor &color, const QString &tip,
                        int size = 16);
QFrame *card();
QFrame *divider();
// tone: success, warning, danger, neutral or info.
QLabel *badge(const QString &text, const QString &tone);
QFrame *statCard(const QString &title, const QString &value, const QString &context,
                 const QString &icon);
// Occupancy bar; rate in 0..1, level "", "almost" or "full".
QProgressBar *bar(double rate, const QString &level);
QWidget *emptyState(const QString &icon, const QString &title, const QString &helper,
                    const QString &action = QString(),
                    const std::function<void()> &onAction = {});
// "label ........ value" line used by the side panels.
QWidget *detailRow(const QString &name, const QString &value, bool mono = false);

void setFlag(QWidget *widget, const char *property, const QVariant &value);
void clear(QLayout *layout);
QString ordinal(int year); // 1st, 2nd, 3rd, 4th
QString mealName(int meal); // 0 breakfast, 1 lunch, 2 dinner
QString dayName(int day);   // 0 Monday
// "‹ 1 … 4 5 6 … 9 ›"; pages count from 0.
QWidget *pager(int page, int pages, const std::function<void(int)> &onPick);
// Stored values are English; these are what the screen shows.
QString genderName(const QString &stored);
QString nationalityName(const QString &stored);
}

#endif // CONTROLS_H
