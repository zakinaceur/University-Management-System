#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <vector>
#include "json.hpp"

class Room
{
public:
    Room();
    Room(std::string number, int floor, int capacity);

    std::string getNumber() const;
    int getFloor() const;
    int getCapacity() const;
    const std::vector<long long> &getOccupantIds() const;

    bool setCapacity(int capacity);
    // A room can only be closed for repairs while nobody lives in it.
    bool setUnderMaintenance(bool underMaintenance);
    bool isUnderMaintenance() const;
    bool addOccupant(long long studentId);
    bool removeOccupant(long long studentId);
    bool hasOccupant(long long studentId) const;

    bool isEmpty() const;
    bool isFull() const;
    int getOccupiedBeds() const;
    int getAvailableBeds() const;
    double getOccupancyRate() const;
    std::string getStatus() const;
    void clearOccupants();

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    std::string m_number;
    int m_floor;
    int m_capacity;
    std::vector<long long> m_occupantIds;
    bool m_underMaintenance = false;
};

#endif // ROOM_H
