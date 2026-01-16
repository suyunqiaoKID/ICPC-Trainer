// ProblemManager.h
#pragma once
#include <vector>
#include "Problem.h"
#include <nlohmann/json.hpp>

class ProblemManager {
public:
    void addProblem(const Problem& problem);
    const std::vector<Problem>& getAllProblems() const;
    std::vector<Problem> filterByRating(int minRating, int maxRating) const;
    std::vector<Problem> filterByTag(const std::string& tag) const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    nlohmann::json getProblems(const nlohmann::json& filter) const;

    // 新增：批量设置题库
    void setProblems(const std::vector<Problem>& problems);
private:
    std::vector<Problem> problems;
};