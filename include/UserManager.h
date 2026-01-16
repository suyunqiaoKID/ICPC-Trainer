#pragma once
#include <string>
#include <unordered_map>
#include "User.h"
#include <nlohmann/json.hpp>

class UserManager {
public:
    UserManager();

    bool registerUser(const nlohmann::json& j);
    User* findUser(const std::string& username);
    nlohmann::json getUserInfo(const std::string& username) const;
    bool checkPassword(const std::string& username, const std::string& password) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // 新增：统一持久化接口
    void save() const;

    bool reportSolvedProblem(const std::string& username, const std::string& problemId);

private:
    std::unordered_map<std::string, User> users;
};