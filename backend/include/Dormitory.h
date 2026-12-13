#ifndef DORMITORY_H
#define DORMITORY_H

#include <string>
#include <vector>
#include "Block.h"
#include "Restaurant.h"
#include "json.hpp"

class Dormitory
{
public:
    Dormitory();
    Dormitory(int id, std::string name, std::string address = "");

    int getId() const;
    std::string getName() const;
    std::string getAddress() const;
    void setName(const std::string &name);
    void setAddress(const std::string &address);

    bool addBlock(const Block &block);
    bool removeBlock(const std::string &blockName);
    Block *findBlock(const std::string &blockName);
    const Block *findBlock(const std::string &blockName) const;
    std::vector<Block> &getBlocks();
    const std::vector<Block> &getBlocks() const;

    Restaurant &getRestaurant();
    const Restaurant &getRestaurant() const;

    Room *findRoom(const std::string &blockName, const std::string &roomNumber);
    const Room *findRoom(const std::string &blockName, const std::string &roomNumber) const;

    bool assignStudentToRoom(long long studentId, const std::string &blockName,
                             const std::string &roomNumber);
    bool removeStudentFromRoom(long long studentId);
    bool hasStudent(long long studentId) const;

    int getBlockCount() const;
    int getRoomCount() const;
    int getTotalCapacity() const;
    int getOccupiedBeds() const;
    int getAvailableBeds() const;
    double getOccupancyRate() const;
    std::string getStatus() const;

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    int m_id;
    std::string m_name;
    std::string m_address;
    std::vector<Block> m_blocks;
    Restaurant m_restaurant;
};

#endif // DORMITORY_H
