#ifndef TOPBAR_H
#define TOPBAR_H

#include <QFrame>

class QAction;
class QLabel;
class QLineEdit;

class TopBar : public QFrame
{
    Q_OBJECT

public:
    explicit TopBar(QWidget *parent = nullptr);

    void setTitle(const QString &title);
    void setUserInitials(const QString &initials);

    // Stays disabled until there is a login screen to return to.
    QAction *logoutAction() const;

signals:
    void searchChanged(const QString &text);

private:
    QLabel *m_title;
    QLineEdit *m_search;
    class QToolButton *m_avatar;
    QAction *m_logout;
};

#endif // TOPBAR_H
