#include "Dormitory.h"
#include <algorithm>

Dormitory::Dormitory()
    : m_id(0),
      m_name(""),
      m_address(""),
      m_restaurant("Restaurant")
{
}

Dormitory::Dormitory(int id, std::string name, std::string address)
    : m_id(id),
      m_name(std::move(name)),
      m_address(std::move(address)),
      m_restaurant(m_name.empty() ? "Restaurant" : m_name + " Restaurant")
{
}

int Dormitory::getId() const { return m_id; }
std::string Dormitory::getName() const { return m_name; }
std::string Dormitory::getAddress() const { return m_address; }

void Dormitory::setName(const std::string &name)
{
    m_name = name;
    if (m_restaurant.getName().empty()) {
        m_restaurant.setName("Restaurant");
    }
}

void Dormitory::setAddress(const std::string &address) { m_address = address; }

bool Dormitory::addBlock(const Block &block)
{
    if (block.getName().empty() || findBlock(block.getName())) {
        return false;
    }
    m_blocks.push_back(block);
    return true;
}

bool Dormitory::removeBlock(const std::string &blockName)
{
    const auto it = std::find_if(m_blocks.begin(), m_blocks.end(),
                                 [&blockName](const Block &block) {
                                     return block.getName() == blockName;
                                 });
    if (it == m_blocks.end()) {
        return false;
    }
    m_blocks.erase(it);
    return true;
}

Block *Dormitory::findBlock(const std::string &blockName)
{
    for (auto &block : m_blocks) {
        if (block.getName() == blockName) {
            return &block;
        }
    }
    return nullptr;
}

const Block *Dormitory::findBlock(const std::string &blockName) const
{
    for (const auto &block : m_blocks) {
        if (block.getName() == blockName) {
            return &block;
        }
    }
    return nullptr;
}

const std::vector<Block> &Dormitory::getBlocks() const { return m_blocks; }
std::vector<Block> &Dormitory::getBlocks() { return m_blocks; }

Restaurant &Dormitory::getRestaurant() { return m_restaurant; }
const Restaurant &Dormitory::getRestaurant() const { return m_restaurant; }

Room *Dormitory::findRoom(const std::string &blockName, const std::string &roomNumber)
{
    Block *block = findBlock(blockName);
    return block ? block->findRoom(roomNumber) : nullptr;
}

const Room *Dormitory::findRoom(const std::string &blockName, const std::string &roomNumber) const
{
    const Block *block = findBlock(blockName);
    return block ? block->findRoom(roomNumber) : nullptr;
}

bool Dormitory::assignStudentToRoom(long long studentId, const std::string &blockName,
                                    const std::string &roomNumber)
{
    if (studentId <= 0) {
        return false;
    }

    Room *target = findRoom(blockName, roomNumber);
    if (!target) {
        return false;
    }

    // Already living in this exact room: nothing to change.
    if (target->hasOccupant(studentId)) {
        return true;
    }

    if (target->isFull() || target->isUnderMaintenance()) {
        return false;
    }

    // A student may only live in one room of a dormitory.
    removeStudentFromRoom(studentId);

    return target->addOccupant(studentId);
}

bool Dormitory::removeStudentFromRoom(long long studentId)
{
    bool removed = false;
    for (auto &block : m_blocks) {
        for (auto &room : block.getRooms()) {
            if (room.removeOccupant(studentId)) {
                removed = true;
            }
        }
    }
    return removed;
}

bool Dormitory::hasStudent(long long studentId) const
{
    if (studentId <= 0) {
        return false;
    }
    for (const auto &block : m_blocks) {
        for (const auto &room : block.getRooms()) {
            if (room.hasOccupant(studentId)) {
                return true;
            }
        }
    }
    return false;
}

int Dormitory::getBlockCount() const { return static_cast<int>(m_blocks.size()); }

int Dormitory::getRoomCount() const
{
    int total = 0;
    for (const auto &block : m_blocks) {
        total += block.getRoomCount();
    }
    return total;
}

int Dormitory::getTotalCapacity() const
{
    int total = 0;
    for (const auto &block : m_blocks) {
        total += block.getTotalCapacity();
    }
    return total;
}

int Dormitory::getOccupiedBeds() const
{
    int total = 0;
    for (const auto &block : m_blocks) {
        total += block.getOccupiedBeds();
    }
    return total;
}

int Dormitory::getAvailableBeds() const
{
    int total = 0;
    for (const auto &block : m_blocks) {
        total += block.getAvailableBeds();
    }
    return total;
}

double Dormitory::getOccupancyRate() const
{
    const int capacity = getTotalCapacity();
    if (capacity <= 0) {
        return 0.0;
    }
    return static_cast<double>(getOccupiedBeds()) / static_cast<double>(capacity);
}

std::string Dormitory::getStatus() const
{
    if (getRoomCount() == 0) {
        return "No rooms";
    }
    if (getAvailableBeds() == 0) {
        return "Full";
    }
    if (getOccupiedBeds() == 0) {
        return "Empty";
    }
    return "Available";
}

nlohmann::json Dormitory::toJson() const
{
    nlohmann::json blocks = nlohmann::json::array();
    for (const auto &block : m_blocks) {
        blocks.push_back(block.toJson());
    }

    nlohmann::json data;
    data["id"] = m_id;
    data["name"] = m_name;
    data["address"] = m_address;
    data["blocks"] = blocks;
    data["restaurant"] = m_restaurant.toJson();
    return data;
}

void Dormitory::fromJson(const nlohmann::json &data)
{
    m_id = data.value("id", 0);
    m_name = data.value("name", "");
    m_address = data.value("address", "");
    m_blocks.clear();

    if (data.contains("blocks") && data["blocks"].is_array()) {
        for (const auto &blockData : data["blocks"]) {
            if (!blockData.is_object()) {
                continue;
            }
            Block block;
            block.fromJson(blockData);
            if (block.getName().empty() || findBlock(block.getName())) {
                continue;
            }
            m_blocks.push_back(block);
        }
    }

    if (data.contains("restaurant") && data["restaurant"].is_object()) {
        m_restaurant.fromJson(data["restaurant"]);
    } else {
        m_restaurant = Restaurant(m_name.empty() ? "Restaurant" : m_name + " Restaurant");
    }
}
