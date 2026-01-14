#pragma once
#include <vector>
#include <string>
#include "User.h"
#include "Problem.h"
#include "ProblemManager.h"

class TrainingPlanManager {
public:
    // 为用户生成训练计划（推荐N道题，避开已做题）
    std::vector<Problem> generatePlan(const User& user, const ProblemManager& problemManager, int num, int minRating, int maxRating, const std::string& tag = "");

    // 标记题目完成
    void markProblemSolved(User& user, const Problem& problem);

    // 保存/加载训练计划（可选扩展）
    void savePlan(const std::vector<Problem>& plan, const std::string& filename) const;
    std::vector<Problem> loadPlan(const std::string& filename) const;

    nlohmann::json generatePlan(const nlohmann::json& request, const User& user, const ProblemManager& problemManager);
};