#include "UserManager.h"
#include <fstream>
#include <iostream>

UserManager::UserManager() {
    loadFromFile("users.json");
}

bool UserManager::registerUser(const nlohmann::json& j) {
    std::cout << "收到原始请求体: " << j.dump() << std::endl;
    std::string username = j.value("username", "");
    std::string password = j.value("password", "");
    std::cout << "username:" << username << "  password:" << password << "  username count:" << users.count(username) << std::endl;
    if (username.empty() || password.empty() || users.count(username)) return false;
    users[username] = User(username, password);
    save();
    std::cout << "新用户已注册：username:" << username << std::endl;
    return true;
}

User* UserManager::findUser(const std::string& username) {
    auto it = users.find(username);
    if (it != users.end()) return &it->second;
    return nullptr;
}

nlohmann::json UserManager::getUserInfo(const std::string& username) const {
    auto it = users.find(username);
    if (it == users.end()) return {{"status", "fail"}, {"message", "user not found"}};
    nlohmann::json j = it->second.toJson();
    j.erase("password"); // 不返回密码
    j["status"] = "ok";
    return j;
}

bool UserManager::checkPassword(const std::string& username, const std::string& password) const {
    auto it = users.find(username);
    if (it == users.end()) return false;
    return it->second.password == password;
}

void UserManager::saveToFile(const std::string& filename) const {
    nlohmann::json arr = nlohmann::json::array();
    for (const auto& kv : users) arr.push_back(kv.second.toJson());
    std::ofstream ofs(filename);
    ofs << arr.dump(2);
}

// 新增：统一持久化接口，写入users.json
void UserManager::save() const {
    saveToFile("users.json");
}

void UserManager::loadFromFile(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs) return;
    nlohmann::json arr;
    ifs >> arr;
    for (const auto& j : arr) {
        User u = User::fromJson(j);
        users[u.username] = u;
    }
}

bool UserManager::reportSolvedProblem(const std::string& username, const std::string& problemId) {
    auto it = users.find(username);
    if (it == users.end()) return false;
    it->second.addSolvedProblem(problemId);
    it->second.addTrainingRecord(problemId); // 也可记录时间等
    save();
    return true;
}