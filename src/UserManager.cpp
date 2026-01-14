#include "UserManager.h"
#include <fstream>

UserManager::UserManager() {
    loadFromFile("users.json");
}

bool UserManager::registerUser(const nlohmann::json& j) {
    std::string name = j.value("name", "");
    std::string password = j.value("password", "");
    if (name.empty() || password.empty() || users.count(name)) return false;
    users[name] = User(name, password);
    saveToFile("users.json");
    return true;
}

User* UserManager::findUser(const std::string& name) {
    auto it = users.find(name);
    if (it != users.end()) return &it->second;
    return nullptr;
}

nlohmann::json UserManager::getUserInfo(const std::string& name) const {
    auto it = users.find(name);
    if (it == users.end()) return {{"status", "fail"}, {"message", "user not found"}};
    nlohmann::json j = it->second.toJson();
    j.erase("password"); // 不返回密码
    j["status"] = "ok";
    return j;
}

bool UserManager::checkPassword(const std::string& name, const std::string& password) const {
    auto it = users.find(name);
    if (it == users.end()) return false;
    return it->second.password == password;
}

void UserManager::saveToFile(const std::string& filename) const {
    nlohmann::json arr = nlohmann::json::array();
    for (const auto& kv : users) arr.push_back(kv.second.toJson());
    std::ofstream ofs(filename);
    ofs << arr.dump(2);
}

void UserManager::loadFromFile(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs) return;
    nlohmann::json arr;
    ifs >> arr;
    for (const auto& j : arr) {
        User u = User::fromJson(j);
        users[u.name] = u;
    }
}

bool UserManager::reportSolvedProblem(const std::string& name, const std::string& problemId) {
    auto it = users.find(name);
    if (it == users.end()) return false;
    it->second.addSolvedProblem(problemId);
    it->second.addTrainingRecord(problemId); // 也可记录时间等
    saveToFile("users.json");
    return true;
}