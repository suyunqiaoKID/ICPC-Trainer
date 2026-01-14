#pragma once
#include <string>
#include <unordered_map>
#include "User.h"
#include <nlohmann/json.hpp>

class UserManager {
public:
    UserManager();

    bool registerUser(const nlohmann::json& j);
    User* findUser(const std::string& name);
    nlohmann::json getUserInfo(const std::string& name) const;
    bool checkPassword(const std::string& name, const std::string& password) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    bool reportSolvedProblem(const std::string& name, const std::string& problemId);

private:
    std::unordered_map<std::string, User> users;
};