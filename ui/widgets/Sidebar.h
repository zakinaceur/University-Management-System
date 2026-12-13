#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QFrame>

#include "PageId.h"

class QButtonGroup;

class Sidebar : public QFrame
{
    Q_OBJECT

public:
    explicit Sidebar(QWidget *parent = nullptr);

    void setCurrentPage(PageId page);

signals:
    void pageRequested(PageId page);

private:
    QButtonGroup *m_group;
};

#endif // SIDEBAR_H
