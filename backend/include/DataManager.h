#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <string>
#include "AccountManager.h"
#include "University.h"

class DataManager
{
public:
    // Saves the staff accounts and the whole university in one JSON file.
    static bool save(const University &university, const AccountManager &accounts,
                     const std::string &path = defaultPath());
    static bool load(University &university, AccountManager &accounts,
                     const std::string &path = defaultPath());

    static std::string defaultPath();
    static const std::string &lastError();

private:
    static std::string s_lastError;
};

#endif // DATAMANAGER_H
