#include "Room.h"
#include <algorithm>

Room::Room()
    : m_number(""),
      m_floor(0),
      m_capacity(0)
{
}

Room::Room(std::string number, int floor, int capacity)
    : m_number(std::move(number)),
      m_floor(floor),
      m_capacity(capacity > 0 ? capacity : 0)
{
}

std::string Room::getNumber() const { return m_number; }
int Room::getFloor() const { return m_floor; }
int Room::getCapacity() const { return m_capacity; }
const std::vector<long long> &Room::getOccupantIds() const { return m_occupantIds; }

bool Room::setCapacity(int capacity)
{
    if (capacity < 1 || capacity < static_cast<int>(m_occupantIds.size())) {
        return false;
    }
    m_capacity = capacity;
    return true;
}

bool Room::addOccupant(long long studentId)
{
    if (studentId <= 0 || m_underMaintenance || isFull() || hasOccupant(studentId)) {
        return false;
    }
    m_occupantIds.push_back(studentId);
    return true;
}

bool Room::removeOccupant(long long studentId)
{
    const auto it = std::find(m_occupantIds.begin(), m_occupantIds.end(), studentId);
    if (it == m_occupantIds.end()) {
        return false;
    }
    m_occupantIds.erase(it);
    return true;
}

bool Room::hasOccupant(long long studentId) const
{
    return std::find(m_occupantIds.begin(), m_occupantIds.end(), studentId) != m_occupantIds.end();
}

bool Room::isEmpty() const { return m_occupantIds.empty(); }
bool Room::isFull() const { return m_capacity > 0 && static_cast<int>(m_occupantIds.size()) >= m_capacity; }
void Room::clearOccupants() { m_occupantIds.clear(); }

int Room::getOccupiedBeds() const { return static_cast<int>(m_occupantIds.size()); }

bool Room::setUnderMaintenance(bool underMaintenance)
{
    if (underMaintenance && !m_occupantIds.empty()) {
        return false;
    }
    m_underMaintenance = underMaintenance;
    return true;
}

bool Room::isUnderMaintenance() const { return m_underMaintenance; }

int Room::getAvailableBeds() const
{
    if (m_underMaintenance) {
        return 0;
    }
    return std::max(0, m_capacity - getOccupiedBeds());
}

double Room::getOccupancyRate() const
{
    if (m_capacity <= 0) {
        return 0.0;
    }
    return static_cast<double>(getOccupiedBeds()) / static_cast<double>(m_capacity);
}

std::string Room::getStatus() const
{
    if (m_underMaintenance) {
        return "Maintenance";
    }
    if (isFull()) {
        return "Full";
    }
    if (getAvailableBeds() == 1) {
        return "Almost full";
    }
    return "Available";
}

nlohmann::json Room::toJson() const
{
    nlohmann::json data;
    data["number"] = m_number;
    data["floor"] = m_floor;
    data["capacity"] = m_capacity;
    data["occupants"] = m_occupantIds;
    data["maintenance"] = m_underMaintenance;
    return data;
}

void Room::fromJson(const nlohmann::json &data)
{
    m_number = data.value("number", "");
    m_floor = data.value("floor", 0);
    m_capacity = data.value("capacity", 0);
    m_underMaintenance = data.value("maintenance", false);
    m_occupantIds.clear();

    if (data.contains("occupants") && data["occupants"].is_array()) {
        for (const auto &item : data["occupants"]) {
            if (!item.is_number_integer()) {
                continue;
            }
            const long long occupantId = item.get<long long>();
            if (occupantId <= 0 || hasOccupant(occupantId)) {
                continue;
            }
            m_occupantIds.push_back(occupantId);
        }
    }

    if (m_capacity < static_cast<int>(m_occupantIds.size())) {
        m_capacity = static_cast<int>(m_occupantIds.size());
    }
}
