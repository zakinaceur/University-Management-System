#ifndef ROOMSVIEW_H
#define ROOMSVIEW_H

#include <QWidget>

class DataService;
class FitBox;
class QVBoxLayout;

// What the user has picked in a rooms view. Owned by the page so it survives
// rebuilds. An empty block or status and floor 0 mean "all".
struct RoomFilter {
    int dormitoryId = 0;
    QString block;
    int floor = 0;
    int state = -1;
    bool table = false;
    int page = 0;
    QString selected; // "block/number" of the last opened room
};

// Filters, then a page of rooms as a grid or a table (frame D7).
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
    QWidget *rooms(int perPage);

    DataService &m_data;
    RoomFilter &m_filter;
    QVBoxLayout *m_rooms;
    FitBox *m_fit = nullptr;
};

#endif // ROOMSVIEW_H
