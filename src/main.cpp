//#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <iostream>
#include <nlohmann/json.hpp>
#include <unordered_map>
#include <random>
#include <sstream>
#include "httplib.h"
#include "UserManager.h"
#include "ProblemManager.h"
#include "TrainingPlanManager.h"
#include "CodeforcesHelper.h"

// CORS 统一设置
void set_cors_headers(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "http://localhost:5173");
    res.set_header("Access-Control-Allow-Headers", "Content-Type,Authorization");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res.set_header("Access-Control-Allow-Credentials", "true");
    std::cout << "[CORS] set_cors_headers called" << std::endl;
}

int main() {
    UserManager userManager;
    ProblemManager problemManager;
    TrainingPlanManager planManager;

    // Token管理
    std::unordered_map<std::string, std::string> token2user;
    auto genToken = []() {
        static std::mt19937_64 rng(std::random_device{}());
        static std::uniform_int_distribution<uint64_t> dist;
        uint64_t v = dist(rng);
        std::stringstream ss;
        ss << std::hex << v;
        return ss.str();
    };

    // token校验工具
    auto checkToken = [&](const httplib::Request& req, const std::string& name) -> bool {
        std::string token;
        auto it = req.headers.find("authorization");
        if (it != req.headers.end()) token = it->second;
        auto tokenIt = token2user.find(token);
        return !token.empty() && tokenIt != token2user.end() && tokenIt->second == name;
    };

    // 预加载题库
    problemManager.loadFromFile("problems.json");

    httplib::Server svr;

    // 通用CORS预检，务必包含 Authorization
    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        set_cors_headers(res);
        res.status = 200;
    });

    // 注册用户
    svr.Post("/api/user", [&](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
        bool ok = userManager.registerUser(reqJson);
        nlohmann::json resp = {{"status", ok ? "ok" : "fail"}};
        set_cors_headers(res);
        res.set_content(resp.dump(), "application/json");
    });

    // 登录接口
    svr.Post("/api/login", [&](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
        std::string name = reqJson.value("name", "");
        std::string password = reqJson.value("password", "");
        bool ok = userManager.checkPassword(name, password);
        nlohmann::json resp;
        if (ok) {
            std::string token = genToken();
            token2user[token] = name;
            resp = {{"status", "ok"}, {"token", token}};
        } else {
            resp = {{"status", "fail"}, {"message", "用户名或密码错误"}};
        }
        set_cors_headers(res);
        res.set_content(resp.dump(), "application/json");
    });

    // 获取用户信息
    svr.Get(R"(/api/user/(\w+))", [&](const httplib::Request& req, httplib::Response& res) {
        std::string name = req.matches[1];
        nlohmann::json info = userManager.getUserInfo(name);
        set_cors_headers(res);
        res.set_content(info.dump(), "application/json");
    });

    // 获取题库
    svr.Get("/api/problems", [&](const httplib::Request& req, httplib::Response& res) {
        int minRating = req.has_param("minRating") ? std::stoi(req.get_param_value("minRating")) : 0;
        int maxRating = req.has_param("maxRating") ? std::stoi(req.get_param_value("maxRating")) : 10000;
        std::string tag = req.has_param("tag") ? req.get_param_value("tag") : "";
        nlohmann::json filter = {{"minRating", minRating}, {"maxRating", maxRating}, {"tag", tag}};
        nlohmann::json problems = problemManager.getProblems(filter);
        set_cors_headers(res);
        res.set_content(problems.dump(), "application/json");
    });

    // 生成训练计划（需token校验）
    svr.Post("/api/plan/generate", [&](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
        std::string name = reqJson.value("name", "");
        if (!checkToken(req, name)) {
            nlohmann::json resp = {{"status", "fail"}, {"message", "未登录或token无效"}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
            return;
        }
        User* user = userManager.findUser(name);
        nlohmann::json plan;
        if (user) {
            plan = planManager.generatePlan(reqJson, *user, problemManager);
        } else {
            plan = {{"status", "fail"}, {"message", "user not found"}};
        }
        set_cors_headers(res);
        res.set_content(plan.dump(), "application/json");
    });

    // 上报做题进度（需token校验+Codeforces校验）
    svr.Post("/api/user/solve", [&](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
        std::string name = reqJson.value("name", "");
        std::string problemId = reqJson.value("problemId", ""); // 形如 "702A"
        if (!checkToken(req, name)) {
            nlohmann::json resp = {{"status", "fail"}, {"message", "未登录或token无效"}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
            return;
        }
        // 解析 contestId 和 index
        std::string contestId, index;
        size_t pos = 0;
        while (pos < problemId.size() && isdigit(problemId[pos])) ++pos;
        contestId = problemId.substr(0, pos);
        index = problemId.substr(pos);

        // 调用 CodeforcesHelper 校验
        bool ac = CodeforcesHelper::hasAccepted(name, contestId, index);
        if (!ac) {
            nlohmann::json resp = {{"status", "fail"}, {"message", "Codeforces未通过该题"}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
            return;
        }

        // 正常上报
        bool ok = userManager.reportSolvedProblem(name, problemId);
        nlohmann::json resp = {{"status", ok ? "ok" : "fail"}};
        if (!ok) resp["message"] = "用户不存在";
        set_cors_headers(res);
        res.set_content(resp.dump(), "application/json");
    });

    std::cout << "服务已启动，监听端口8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}