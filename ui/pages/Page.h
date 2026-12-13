#ifndef PAGE_H
#define PAGE_H

#include <QWidget>

#include "PageId.h"

class DataService;
class QHBoxLayout;
class QLabel;
class QVBoxLayout;

// Base of every screen behind the sidebar: a header (title, badge, subtitle,
// actions) over a body that is rebuilt on refresh.
class Page : public QWidget
{
    Q_OBJECT

public:
    Page(DataService &data, const QString &title, QWidget *parent = nullptr);

    // Text for the top bar.
    virtual QString title() const;

    // Called when shown and whenever the data changes.
    virtual void refresh() = 0;

    // Back to the first view (sidebar click).
    virtual void reset() {}

signals:
    void titleChanged();
    void pageRequested(PageId page);
    void studentRequested(long long id);
    void roomRequested(int dormitoryId, const QString &block, const QString &room);
    void menuRequested(int dormitoryId);

protected:
    void setHeading(const QString &heading, const QString &subtitle, QWidget *badge = nullptr);
    QHBoxLayout *actions() const { return m_actions; }
    QVBoxLayout *body() const { return m_body; }
    void fillHeight(); // lets the body take all the height that is left
    void clearPage(); // empties the actions and the body

    DataService &m_data;

private:
    QString m_title;
    QLabel *m_heading;
    QLabel *m_subtitle;
    QHBoxLayout *m_badge;
    QHBoxLayout *m_actions;
    QVBoxLayout *m_body;
};

#endif // PAGE_H
