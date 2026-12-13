#ifndef DORMITORIESPAGE_H
#define DORMITORIESPAGE_H

#include "pages/Page.h"
#include "pages/RoomsView.h"

// The card list (D5) and, after View, one dormitory with its tabs (D6).
class DormitoriesPage : public Page
{
    Q_OBJECT

public:
    explicit DormitoriesPage(DataService &data, QWidget *parent = nullptr);

    QString title() const override;
    void refresh() override;
    void reset() override;
    void open(int dormitoryId);

signals:
    void blockRequested(int dormitoryId, const QString &block);

private:
    void showList();
    void showDetails(const class Dormitory &dormitory);
    QWidget *cards(int perPage);
    QWidget *blockList(int dormitoryId, bool withActions);
    QWidget *blockTable(const Dormitory &dormitory, bool withActions, int perPage);

    int m_open = 0; // 0 = the list
    int m_tab = 0;
    int m_listPage = 0;
    int m_blockPage = 0;
    RoomFilter m_rooms;
};

#endif // DORMITORIESPAGE_H
