#include "Block.h"
#include <algorithm>

Block::Block() = default;

Block::Block(std::string name)
    : m_name(std::move(name))
{
}

std::string Block::getName() const { return m_name; }
void Block::setName(const std::string &name) { m_name = name; }

bool Block::addRoom(const Room &room)
{
    if (room.getNumber().empty() || room.getCapacity() < 1 || findRoom(room.getNumber())) {
        return false;
    }
    m_rooms.push_back(room);
    return true;
}

bool Block::removeRoom(const std::string &roomNumber)
{
    const auto it = std::find_if(m_rooms.begin(), m_rooms.end(),
                                 [&roomNumber](const Room &room) {
                                     return room.getNumber() == roomNumber;
                                 });
    if (it == m_rooms.end()) {
        return false;
    }
    m_rooms.erase(it);
    return true;
}

Room *Block::findRoom(const std::string &roomNumber)
{
    for (auto &room : m_rooms) {
        if (room.getNumber() == roomNumber) {
            return &room;
        }
    }
    return nullptr;
}

const Room *Block::findRoom(const std::string &roomNumber) const
{
    for (const auto &room : m_rooms) {
        if (room.getNumber() == roomNumber) {
            return &room;
        }
    }
    return nullptr;
}

std::vector<Room> &Block::getRooms() { return m_rooms; }
const std::vector<Room> &Block::getRooms() const { return m_rooms; }

int Block::getRoomCount() const { return static_cast<int>(m_rooms.size()); }

int Block::getTotalCapacity() const
{
    int total = 0;
    for (const auto &room : m_rooms) {
        total += room.getCapacity();
    }
    return total;
}

int Block::getOccupiedBeds() const
{
    int total = 0;
    for (const auto &room : m_rooms) {
        total += room.getOccupiedBeds();
    }
    return total;
}

int Block::getAvailableBeds() const
{
    int total = 0;
    for (const auto &room : m_rooms) {
        total += room.getAvailableBeds();
    }
    return total;
}

double Block::getOccupancyRate() const
{
    const int capacity = getTotalCapacity();
    if (capacity <= 0) {
        return 0.0;
    }
    return static_cast<double>(getOccupiedBeds()) / static_cast<double>(capacity);
}

nlohmann::json Block::toJson() const
{
    nlohmann::json rooms = nlohmann::json::array();
    for (const auto &room : m_rooms) {
        rooms.push_back(room.toJson());
    }

    nlohmann::json data;
    data["name"] = m_name;
    data["rooms"] = rooms;
    return data;
}

void Block::fromJson(const nlohmann::json &data)
{
    m_name = data.value("name", "");
    m_rooms.clear();

    if (data.contains("rooms") && data["rooms"].is_array()) {
        for (const auto &roomData : data["rooms"]) {
            if (!roomData.is_object()) {
                continue;
            }
            Room room;
            room.fromJson(roomData);
            if (room.getNumber().empty() || room.getCapacity() < 1
                || findRoom(room.getNumber())) {
                continue;
            }
            m_rooms.push_back(room);
        }
    }
}
