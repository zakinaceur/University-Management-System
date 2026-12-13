#ifndef BLOCK_H
#define BLOCK_H

#include <string>
#include <vector>
#include "Room.h"
#include "json.hpp"

class Block
{
public:
    Block();
    explicit Block(std::string name);

    std::string getName() const;
    void setName(const std::string &name);

    bool addRoom(const Room &room);
    bool removeRoom(const std::string &roomNumber);
    Room *findRoom(const std::string &roomNumber);
    const Room *findRoom(const std::string &roomNumber) const;
    std::vector<Room> &getRooms();
    const std::vector<Room> &getRooms() const;

    int getRoomCount() const;
    int getTotalCapacity() const;
    int getOccupiedBeds() const;
    int getAvailableBeds() const;
    double getOccupancyRate() const;

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    std::string m_name;
    std::vector<Room> m_rooms;
};

#endif // BLOCK_H
