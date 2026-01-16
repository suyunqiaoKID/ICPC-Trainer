#pragma once
#include <string>
#include <set>
#include <vector>
#include <nlohmann/json.hpp>

class User {
public:
    User() = default;
    User(const std::string& username, int rating);
    User(const std::string& username, const std::string& password);

    std::string getUsername() const;
    int getRating() const;
    void setRating(int newRating);

    void addSolvedProblem(const std::string& problemId);
    bool hasSolvedProblem(const std::string& problemId) const;

    void addTrainingRecord(const std::string& record);
    const std::vector<std::string>& getTrainingHistory() const;

    // 新增：训练计划加减分历史
    void addRatingChangeRecord(const std::string& record);
    const std::vector<std::string>& getRatingChangeHistory() const;

    nlohmann::json toJson() const;
    static User fromJson(const nlohmann::json& j);

    std::string username;
    std::string password;
    int rating = 0;
    std::set<std::string> solvedProblems;
    std::vector<std::string> trainingHistory;
    std::vector<std::string> ratingChangeHistory; // 新增
};