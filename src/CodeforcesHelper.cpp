#include "CodeforcesHelper.h"
#include "httplib.h"
#include <nlohmann/json.hpp>
#include <iostream>

bool CodeforcesHelper::hasAccepted(const std::string& handle, const std::string& contestId, const std::string& index) {
    httplib::Client cli("https://codeforces.com");
    std::string api = "/api/user.status?handle=" + handle + "&from=1&count=1000";
    auto res = cli.Get(api.c_str());
    if (!res || res->status != 200) return false;

    nlohmann::json j = nlohmann::json::parse(res->body, nullptr, false);
    if (j["status"] != "OK") return false;

    for (const auto& sub : j["result"]) {
        if (sub.contains("verdict") && sub["verdict"] == "OK" &&
            sub.contains("problem") &&
            std::to_string(sub["problem"]["contestId"].get<int>()) == contestId &&
            sub["problem"]["index"] == index) {
            return true;
        }
    }
    return false;
}

int CodeforcesHelper::getRating(const std::string& handle) {
    httplib::Client cli("https://codeforces.com");
    std::string api = "/api/user.info?handles=" + handle;
    auto res = cli.Get(api.c_str());
    if (!res || res->status != 200) return -1;

    nlohmann::json j = nlohmann::json::parse(res->body, nullptr, false);
    if (j["status"] != "OK") return -1;

    if (!j["result"].empty() && j["result"][0].contains("rating")) {
        return j["result"][0]["rating"].get<int>();
    }
    return -1;
}

std::vector<Problem> CodeforcesHelper::fetchAllProblems() {
    std::vector<Problem> result;
    httplib::Client cli("https://codeforces.com");
    auto res = cli.Get("/api/problemset.problems");
    if (!res || res->status != 200) {
        std::cerr << "[CodeforcesHelper] 拉取题库失败" << std::endl;
        return result;
    }
    try {
        auto j = nlohmann::json::parse(res->body, nullptr, false);
        if (j["status"] != "OK") return result;
        for (const auto& p : j["result"]["problems"]) {
            std::string contestId = std::to_string(p.value("contestId", 0));
            std::string index = p.value("index", "");
            std::string name = p.value("name", "");
            int rating = p.value("rating", 0);
            std::vector<std::string> tags = p.value("tags", std::vector<std::string>());
            result.emplace_back(contestId, index, name, rating, tags);
        }
    } catch (const std::exception& e) {
        std::cerr << "[CodeforcesHelper] 解析题库失败: " << e.what() << std::endl;
    }
    return result;
}