#include "TrainingPlanManager.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <random>

std::vector<Problem> TrainingPlanManager::generatePlan(const User& user, const ProblemManager& problemManager, int num, int minRating, int maxRating, const std::string& tag) {
    std::vector<Problem> candidates;
    // 先按难度筛选
    auto filtered = problemManager.filterByRating(minRating, maxRating);
    // 再按标签筛选（如有）
    if (!tag.empty()) {
        std::vector<Problem> tagFiltered;
        for (const auto& p : filtered) {
            for (const auto& t : p.getTags()) {
                if (t == tag) {
                    tagFiltered.push_back(p);
                    break;
                }
            }
        }
        filtered = tagFiltered;
    }
    // 排除已做题
    for (const auto& p : filtered) {
        if (!user.hasSolvedProblem(p.getId())) {
            candidates.push_back(p);
        }
    }
    // 随机选取num道题
    std::shuffle(candidates.begin(), candidates.end(), std::mt19937{std::random_device{}()});
    if (candidates.size() > num) candidates.resize(num);
    return candidates;
}

void TrainingPlanManager::markProblemSolved(User& user, const Problem& problem) {
    user.addSolvedProblem(problem.getId());
}

void TrainingPlanManager::savePlan(const std::vector<Problem>& plan, const std::string& filename) const {
    nlohmann::json j;
    for (const auto& p : plan) {
        j.push_back(p.toJson());
    }
    std::ofstream ofs(filename);
    ofs << j.dump(4);
}

std::vector<Problem> TrainingPlanManager::loadPlan(const std::string& filename) const {
    std::vector<Problem> plan;
    std::ifstream ifs(filename);
    if (!ifs) return plan;
    nlohmann::json j;
    ifs >> j;
    for (const auto& item : j) {
        plan.push_back(Problem::fromJson(item));
    }
    return plan;
}

nlohmann::json TrainingPlanManager::generatePlan(const nlohmann::json& request, const User& user, const ProblemManager& problemManager) {
    int num = request.value("num", 5);
    int minRating = request.value("minRating", 800);
    int maxRating = request.value("maxRating", 1200);
    std::string tag = request.value("tag", "");
    std::vector<Problem> candidates;
    auto filtered = problemManager.filterByRating(minRating, maxRating);
    if (!tag.empty()) {
        std::vector<Problem> tagFiltered;
        for (const auto& p : filtered) {
            if (std::find(p.getTags().begin(), p.getTags().end(), tag) != p.getTags().end()) {
                tagFiltered.push_back(p);
            }
        }
        filtered = tagFiltered;
    }
    for (const auto& p : filtered) {
        if (!user.hasSolvedProblem(p.getId())) {
            candidates.push_back(p);
        }
    }
    std::shuffle(candidates.begin(), candidates.end(), std::mt19937{std::random_device{}()});
    if (candidates.size() > num) candidates.resize(num);
    nlohmann::json plan = nlohmann::json::array();
    for (const auto& p : candidates) {
        plan.push_back(p.toJson());
    }
    return plan;
}