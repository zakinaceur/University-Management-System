#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <string>
#include "University.h"

class DataManager
{
public:
    static bool save(const University &university, const std::string &path = defaultPath());
    static bool load(University &university, const std::string &path = defaultPath());

    static std::string defaultPath();
    static const std::string &lastError();

private:
    static std::string s_lastError;
};

#endif // DATAMANAGER_H
