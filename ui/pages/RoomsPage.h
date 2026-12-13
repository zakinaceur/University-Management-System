#ifndef ROOMSPAGE_H
#define ROOMSPAGE_H

#include "pages/Page.h"
#include "pages/RoomsView.h"

class RoomsPage : public Page
{
    Q_OBJECT

public:
    explicit RoomsPage(DataService &data, QWidget *parent = nullptr);

    void refresh() override;
    // Opens the grid on one block, e.g. from a dormitory's block table.
    void showBlock(int dormitoryId, const QString &block);

private:
    void updateHeading();

    RoomFilter m_filter;
};

#endif // ROOMSPAGE_H
