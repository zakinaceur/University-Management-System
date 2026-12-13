#ifndef TOAST_H
#define TOAST_H

#include <QWidget>

class QVBoxLayout;

// Messages stacked in the bottom-right corner. Successes disappear after four
// seconds, errors stay until closed.
class ToastStack : public QWidget
{
    Q_OBJECT

public:
    explicit ToastStack(QWidget *window);

    void post(const QString &message, bool isError);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void reposition();

    QVBoxLayout *m_layout;
};

#endif // TOAST_H
