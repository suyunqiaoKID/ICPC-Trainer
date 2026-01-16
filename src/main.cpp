//#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <iostream>
#include <nlohmann/json.hpp>
#include <unordered_map>
#include <random>
#include <sstream>
#include <fstream>
#include "httplib.h"
#include "UserManager.h"
#include "ProblemManager.h"
#include "TrainingPlanManager.h"
#include "CodeforcesHelper.h"
#include "AIPlanHelper.h"

// CORS 统一设置
void set_cors_headers(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "http://localhost:5173");
    res.set_header("Access-Control-Allow-Headers", "Content-Type,Authorization");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res.set_header("Access-Control-Allow-Credentials", "true");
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

    // 启动时拉取Codeforces题库
    std::cout << "正在从Codeforces拉取题库..." << std::endl;
    auto cfProblems = CodeforcesHelper::fetchAllProblems();
    std::cout << "题库拉取完成，题目数量: " << cfProblems.size() << std::endl;
    problemManager.setProblems(cfProblems);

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
        std::cout << "注册用户调试：ok值为" << ok << std::endl;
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

    // 生成训练计划（AI智能推荐，需token校验）
    svr.Post("/api/plan/generate", [&](const httplib::Request& req, httplib::Response& res) {
    nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
    std::string username = reqJson.value("username", "");
    if (!checkToken(req, username)) {
        nlohmann::json resp = {{"status", "fail"}, {"message", "未登录或token无效"}};
        set_cors_headers(res);
        res.set_content(resp.dump(), "application/json");
        return;
    }
    User* user = userManager.findUser(username);
    nlohmann::json plan;
    if (user) {
        try {
            // 解析目标
            std::string target = reqJson.value("target", "30天内提升算法能力");
            int daily_time = reqJson.value("daily_time", 2);

            // 构造题库（只取未做过的题目，不做rating过滤，全部传递给AIPlanHelper）
            std::vector<Problem> problems;
            if (reqJson.contains("problems") && reqJson["problems"].is_array()) {
                std::cout << "走了if分支" << std::endl;
                for (const auto& p : reqJson["problems"]) {
                    problems.push_back(Problem::fromJson(p));
                }
            } else {
                std::cout << "走了else分支" << std::endl;
                auto all = problemManager.getAllProblems();
                int total = 0, unsolved = 0;
                for (const auto& p : all) {
                    ++total;
                    if (!user->hasSolvedProblem(p.getId())) {
                        ++unsolved;
                        problems.push_back(p);
                    }
                }
                std::cout << "题库总数: " << total << "，未做过的题数: " << unsolved << std::endl;
                std::cout << "最终传递给AIPlanHelper的题数: " << problems.size() << std::endl;
            }

            // 调用AI智能训练计划
            std::string ai_raw = AIPlanHelper::getAIPlan(*user, target, problems, daily_time);
            nlohmann::json ai_plan = AIPlanHelper::parseAIPlan(ai_raw);
            plan = {{"status", "ok"}, {"plan", ai_plan}};
        } catch (const std::exception& e) {
                plan = {{"status", "fail"}, {"message", e.what()}};
            }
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

    // 获取Codeforces rating
    svr.Get(R"(/api/codeforces/rating/(\w+))", [&](const httplib::Request& req, httplib::Response& res) {
        std::string handle = req.matches[1];
        int rating = CodeforcesHelper::getRating(handle);
        nlohmann::json resp = {{"status", "ok"}, {"rating", rating}};
        set_cors_headers(res);
        res.set_content(resp.dump(), "application/json");
    });

    // 保存训练计划
    svr.Post("/api/plan/save", [&](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
        std::string username = reqJson.value("username", "");
        nlohmann::json plan = reqJson["plan"];
        std::string filename = "plans/" + username + "_plan.json";
        // 确保 plans 目录存在
        system("mkdir -p plans");
        std::ofstream ofs(filename);
        if (ofs) {
            ofs << plan.dump(2);
            ofs.close();
            nlohmann::json resp = {{"status", "ok"}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
        } else {
            nlohmann::json resp = {{"status", "fail"}, {"message", "无法保存计划"}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
        }
    });

    // 获取已保存的训练计划
    svr.Get(R"(/api/plan/saved/(\w+))", [&](const httplib::Request& req, httplib::Response& res) {
        std::string username = req.matches[1];
        std::string filename = "plans/" + username + "_plan.json";
        nlohmann::json plan;
        std::ifstream ifs(filename);
        if (ifs) {
            ifs >> plan;
            ifs.close();
            nlohmann::json resp = {{"status", "ok"}, {"plan", plan}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
        } else {
            nlohmann::json resp = {{"status", "fail"}, {"message", "未找到已保存计划"}};
            set_cors_headers(res);
            res.set_content(resp.dump(), "application/json");
        }
    });

        // 删除已保存的训练计划
    svr.Post("/api/plan/delete", [&](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json reqJson = nlohmann::json::parse(req.body, nullptr, false);
        std::string username = reqJson.value("username", "");
        std::string filename = "plans/" + username + "_plan.json";
        nlohmann::json resp;

        // 读取计划内容
        nlohmann::json planJson;
        std::ifstream ifs(filename);
        if (ifs) {
            ifs >> planJson;
            ifs.close();
        }

        // 获取用户信息
        User* user = userManager.findUser(username);
        int delta = 0;
        if (user && planJson.is_array()) {
            // 统计计划题目
            std::vector<std::string> allIds;
            std::vector<int> ratings;
            for (const auto& day : planJson) {
                if (day.contains("problems") && day["problems"].is_array()) {
                    for (const auto& p : day["problems"]) {
                        std::string pid = p.value("id", "");
                        int rating = p.value("rating", 0);
                        if (!pid.empty()) allIds.push_back(pid);
                        if (rating > 0) ratings.push_back(rating);
                    }
                }
            }
            int total = allIds.size();
            int solved = 0;
            for (const auto& pid : allIds) {
                if (user->hasSolvedProblem(pid)) ++solved;
            }
            int oldRating = user->getRating();
            double complete = total > 0 ? (double)solved / total : 0.0;
            double avgRating = 0;
            if (!ratings.empty()) {
                int sum = 0;
                for (int r : ratings) sum += r;
                avgRating = (double)sum / ratings.size();
            }
            // 加减分规则
            int delta = 0;
            if (oldRating == 0 && complete > 0) {
                // 新用户激励
                delta = std::max(400, int(complete * avgRating));
                if (complete == 1.0) delta = std::max(delta, int(avgRating));
            } else if (oldRating >= 2000 && complete < 0.4 && avgRating >= 1200) {
                // 高分用户惩罚
                delta = -500;
            } else {
                // 一般情况
                if (complete >= 0.8) {
                    delta = avgRating / 8;
                } else if (complete >= 0.5) {
                    delta = avgRating / 15;
                } else {
                    delta = -((1 - complete) * avgRating / 10);
                }
            }
            int newRating = std::max(0, oldRating + delta);
            user->setRating(newRating);
            std::cout << "[Rating调试] 计划题目总数: " << total << std::endl;
            std::cout << "[Rating调试] 已完成题数: " << solved << std::endl;
            std::cout << "[Rating调试] 完成度: " << complete << std::endl;
            std::cout << "[Rating调试] 平均难度: " << avgRating << std::endl;
            std::cout << "[Rating调试] 原始rating: " << oldRating << std::endl;
            std::cout << "[Rating调试] 加减分: " << delta << std::endl;
            std::cout << "[Rating调试] 新rating: " << newRating << std::endl;
            user->setRating(newRating);
            user->addRatingChangeRecord(
                "删除计划: 完成度=" + std::to_string(complete) +
                ", 平均难度=" + std::to_string(avgRating) +
                ", 加减分=" + std::to_string(delta) +
                ", 新rating=" + std::to_string(newRating)
            );
            userManager.save(); // 如果有持久化
            resp["rating_change"] = delta;
            resp["new_rating"] = newRating;
            resp["complete"] = complete;
            resp["avgRating"] = avgRating;
        }

        // 删除计划文件
        if (std::remove(filename.c_str()) == 0) {
            resp["status"] = "ok";
        } else {
            resp["status"] = "fail";
            resp["message"] = "删除失败或文件不存在";
        }
        set_cors_headers(res);
        res.set_content(resp.dump(), "application/json");
    });

    std::cout << "服务已启动，监听端口8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}