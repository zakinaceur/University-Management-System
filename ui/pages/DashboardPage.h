#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include "pages/Page.h"

// Frame D1. Every number is computed from the data.
class DashboardPage : public Page
{
    Q_OBJECT

public:
    explicit DashboardPage(DataService &data, QWidget *parent = nullptr);
    void refresh() override;

private:
    int m_dormitoryPage = 0;
};

#endif // DASHBOARDPAGE_H
