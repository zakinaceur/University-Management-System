#ifndef DATAMANAGER_H
#define DATAMANAGER_H
#include "json.hpp"
#include <cstring>
using nlohmann::json;
class DataManager
{
    static void save();
    static void load();
};

#endif // DATAMANAGER_H
