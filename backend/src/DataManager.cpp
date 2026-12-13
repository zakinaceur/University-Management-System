#include "DataManager.h"
#include <fstream>
#include <sstream>

std::string DataManager::s_lastError = "";

namespace
{
constexpr int kFileVersion = 2;
}

std::string DataManager::defaultPath()
{
    return "unidorms_data.json";
}

const std::string &DataManager::lastError()
{
    return s_lastError;
}

bool DataManager::save(const University &university, const AccountManager &accounts,
                       const std::string &path)
{
    s_lastError.clear();

    std::ofstream file(path, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        s_lastError = "Could not open file for writing: " + path;
        return false;
    }

    file << serialize(university, accounts);
    if (!file.good()) {
        s_lastError = "Failed while writing file: " + path;
        return false;
    }

    file.close();
    return true;
}

bool DataManager::load(University &university, AccountManager &accounts,
                       const std::string &path)
{
    s_lastError.clear();

    std::ifstream file(path);
    if (!file.is_open()) {
        s_lastError = "Could not open file for reading: " + path;
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return deserialize(buffer.str(), university, accounts);
}

std::string DataManager::serialize(const University &university, const AccountManager &accounts)
{
    nlohmann::json root;
    root["version"] = kFileVersion;
    root["accounts"] = accounts.toJson();
    root["university"] = university.toJson();
    return root.dump(2);
}

bool DataManager::deserialize(const std::string &text, University &university,
                              AccountManager &accounts)
{
    s_lastError.clear();

    nlohmann::json root;
    try {
        root = nlohmann::json::parse(text);
    } catch (const nlohmann::json::parse_error &error) {
        s_lastError = std::string("Invalid JSON: ") + error.what();
        return false;
    }

    if (!root.is_object() || !root.contains("university")
        || !root["university"].is_object()) {
        s_lastError = "File does not contain university data.";
        return false;
    }

    if (root.contains("version") && root["version"].is_number_integer()) {
        const int version = root["version"].get<int>();
        if (version > kFileVersion) {
            s_lastError = "Unsupported file version: " + std::to_string(version);
            return false;
        }
    }

    // Well-formed JSON can still hold the wrong types, which throws.
    try {
        if (root.contains("accounts") && root["accounts"].is_array()) {
            accounts.fromJson(root["accounts"]);
        } else {
            accounts.fromJson(nlohmann::json::array());
        }

        // Files saved before accounts existed, or a file with no account left,
        // still need someone who can sign in.
        if (accounts.getAccountCount() == 0) {
            accounts.ensureDefaultAdmin();
        }

        university.fromJson(root["university"]);
    } catch (const std::exception &error) {
        s_lastError = std::string("Unexpected data: ") + error.what();
        return false;
    }
    return true;
}
