#pragma once
#include <vector>
#include <string>
#include "Problem.h"

class ProblemManager {
public:
    // 添加题目
    void addProblem(const Problem& problem);
    // 获取所有题目
    const std::vector<Problem>& getAllProblems() const;
    // 按难度筛选
    std::vector<Problem> filterByRating(int minRating, int maxRating) const;
    // 按标签筛选
    std::vector<Problem> filterByTag(const std::string& tag) const;
    // 保存/加载题库
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    nlohmann::json getProblems(const nlohmann::json& filter) const;

private:
    std::vector<Problem> problems;
};