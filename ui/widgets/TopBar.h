#ifndef TOPBAR_H
#define TOPBAR_H

#include <QFrame>

class QAction;
class QLabel;
class QLineEdit;
class QMenu;
class QToolButton;

class TopBar : public QFrame
{
    Q_OBJECT

public:
    explicit TopBar(QWidget *parent = nullptr);

    void setTitle(const QString &title);
    void setUserInitials(const QString &initials);
    QAction *logoutAction() const;
    // The bell's drop-down; filled by the window before it opens.
    QMenu *notificationMenu() const;

signals:
    void searchSubmitted(const QString &text);
    void languageChosen(const QString &code);

private:
    QLabel *m_title;
    QLineEdit *m_search;
    QToolButton *m_avatar;
    QMenu *m_notifications;
    QAction *m_logout;
};

#endif // TOPBAR_H
