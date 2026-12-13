#ifndef ROOMSVIEW_H
#define ROOMSVIEW_H

#include <QWidget>

class DataService;
class QVBoxLayout;

// What the user has picked in a rooms view. Owned by the page so it survives
// rebuilds. An empty block or status and floor 0 mean "all".
struct RoomFilter {
    int dormitoryId = 0;
    QString block;
    int floor = 0;
    int state = -1;
    bool table = false;
    int limit = 9;
    QString selected; // "block/number" of the last opened room
};

// Filters, grid or table, and Load more (frame D7).
class RoomsView : public QWidget
{
    Q_OBJECT

public:
    RoomsView(DataService &data, RoomFilter &filter, bool fixedDormitory,
              QWidget *parent = nullptr);

signals:
    void roomRequested(int dormitoryId, const QString &block, const QString &room);
    void filterChanged();

private:
    void build(bool fixedDormitory);
    void rebuildRooms();

    DataService &m_data;
    RoomFilter &m_filter;
    QVBoxLayout *m_rooms;
};

#endif // ROOMSVIEW_H
