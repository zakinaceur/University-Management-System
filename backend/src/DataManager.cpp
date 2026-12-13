#include "DataManager.h"
#include <fstream>
#include <sstream>

std::string DataManager::s_lastError = "";

std::string DataManager::defaultPath()
{
    return "unidorms_data.json";
}

const std::string &DataManager::lastError()
{
    return s_lastError;
}

bool DataManager::save(const University &university, const std::string &path)
{
    s_lastError.clear();

    nlohmann::json root;
    root["version"] = 1;
    root["university"] = university.toJson();

    std::ofstream file(path, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        s_lastError = "Could not open file for writing: " + path;
        return false;
    }

    file << root.dump(2);
    if (!file.good()) {
        s_lastError = "Failed while writing file: " + path;
        return false;
    }

    file.close();
    return true;
}

bool DataManager::load(University &university, const std::string &path)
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

    nlohmann::json root;
    try {
        root = nlohmann::json::parse(buffer.str());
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
        if (version > 1) {
            s_lastError = "Unsupported file version: " + std::to_string(version);
            return false;
        }
    }

    university.fromJson(root["university"]);
    return true;
}
