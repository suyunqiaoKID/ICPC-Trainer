#include "AIPlanHelper.h"
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <iostream>
#include <algorithm>

std::string AIPlanHelper::getAIPlan(
    const User& user,
    const std::string& target,
    const std::vector<Problem>& problems,
    int daily_time
) {
    nlohmann::json req;
    req["username"] = user.username;
    req["rating"] = user.rating;
    req["solved_problems"] = std::vector<std::string>(user.solvedProblems.begin(), user.solvedProblems.end());
    req["target"] = target;
    req["daily_time"] = daily_time;
    req["problems"] = nlohmann::json::array();

    std::vector<Problem> shuffled = problems;
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(shuffled.begin(), shuffled.end(), g);

    int count = 0;

    for (const auto& p : shuffled) {
        if (p.getRating() > 0) {
            req["problems"].push_back({
                {"id", p.getId()},
                {"name", p.getName()},
                {"rating", p.getRating()},
                {"tags", p.getTags()}
            });
            count++;
        }
        if (count >= 20) break;
    }

    std::cout << "[AIPlanHelper] 请求体: " << req.dump(2) << std::endl;

    httplib::Client cli("http://localhost:8000");
    cli.set_connection_timeout(60, 0);
    cli.set_read_timeout(180, 0);
    auto res = cli.Post(
        "/generate_plan",
        req.dump(),
        "application/json"
    );
    if (!res) {
        std::cerr << "[AIPlanHelper ERROR] 无法连接AI服务 (localhost:8000)" << std::endl;
        throw std::runtime_error("无法连接AI服务");
    }
    if (res->status != 200) {
        std::cerr << "[AIPlanHelper ERROR] AI服务返回错误: " << res->status << " " << res->body << std::endl;
        std::string err = "AI服务返回错误: " + std::to_string(res->status) + " " + res->body;
        throw std::runtime_error(err);
    }
    std::cout << "[AIPlanHelper] AI服务返回: " << res->body << std::endl;
    return res->body;
}

nlohmann::json AIPlanHelper::parseAIPlan(const std::string& ai_response) {
    nlohmann::json resp = nlohmann::json::parse(ai_response, nullptr, false);
    if (!resp.is_object() || !resp.contains("plan")) {
        std::cerr << "[AIPlanHelper ERROR] AI返回格式错误: " << ai_response << std::endl;
        throw std::runtime_error("AI返回格式错误");
    }
    // 处理 markdown 包裹的 JSON
    std::string planStr = resp["plan"].get<std::string>();
    size_t start = planStr.find('{');
    size_t end = planStr.rfind('}');
    if (start == std::string::npos || end == std::string::npos) {
        throw std::runtime_error("AI返回plan字段格式错误");
    }
    std::string jsonStr = planStr.substr(start, end - start + 1);
    nlohmann::json planObj = nlohmann::json::parse(jsonStr, nullptr, false);
    return planObj;
}