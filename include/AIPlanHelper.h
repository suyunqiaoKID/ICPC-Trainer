#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "User.h"
#include "Problem.h"

class AIPlanHelper {
public:
    static std::string getAIPlan(
        const User& user,
        const std::string& target,
        const std::vector<Problem>& problems,
        int daily_time = 2
    );

    static nlohmann::json parseAIPlan(const std::string& ai_response);
};