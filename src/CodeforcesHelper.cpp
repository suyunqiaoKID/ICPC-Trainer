#include "CodeforcesHelper.h"
#include "httplib.h"
#include <nlohmann/json.hpp>

bool CodeforcesHelper::hasAccepted(const std::string& handle, const std::string& contestId, const std::string& index) {
    httplib::Client cli("https://codeforces.com");
    std::string api = "/api/user.status?handle=" + handle + "&from=1&count=1000";
    auto cfRes = cli.Get(api.c_str());
    if (!cfRes || cfRes->status != 200) return false;
    nlohmann::json cfJson = nlohmann::json::parse(cfRes->body, nullptr, false);
    if (cfJson["status"] != "OK") return false;
    for (const auto& sub : cfJson["result"]) {
        if (sub.contains("verdict") && sub["verdict"] == "OK" &&
            sub.contains("problem") &&
            std::to_string(sub["problem"]["contestId"].get<int>()) == contestId &&
            sub["problem"]["index"] == index) {
            return true;
        }
    }
    return false;
}