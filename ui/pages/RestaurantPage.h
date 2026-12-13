#ifndef RESTAURANTPAGE_H
#define RESTAURANTPAGE_H

#include "pages/Page.h"

class QVBoxLayout;
class ToggleSwitch;

// Frames D9: today's menu, the week and the statistics.
class RestaurantPage : public Page
{
    Q_OBJECT

public:
    explicit RestaurantPage(DataService &data, QWidget *parent = nullptr);

    void refresh() override;
    void open(int dormitoryId);

private:
    void buildToday(QVBoxLayout *layout);
    void buildWeek(QVBoxLayout *layout);
    void buildStatistics(QVBoxLayout *layout);

    int m_dormitory = 0;
    int m_tab = 0;
    bool m_editing = false; // a change made here must not rebuild the editor
    ToggleSwitch *m_published = nullptr;
};

#endif // RESTAURANTPAGE_H
