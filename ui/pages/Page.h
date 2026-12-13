#ifndef PAGE_H
#define PAGE_H

#include <QWidget>

class QLabel;
class QVBoxLayout;

// Base of every screen behind the sidebar: a title, a muted subtitle and a
// vertical content area. MainWindow provides the scrolling and the centring.
class Page : public QWidget
{
    Q_OBJECT

public:
    explicit Page(const QString &title, QWidget *parent = nullptr);

    QString title() const;

    // Called every time the page is shown.
    virtual void refresh();

protected:
    void setSubtitle(const QString &subtitle);
    QVBoxLayout *contentLayout() const;

private:
    QString m_title;
    QLabel *m_subtitle;
    QVBoxLayout *m_layout;
};

#endif // PAGE_H
