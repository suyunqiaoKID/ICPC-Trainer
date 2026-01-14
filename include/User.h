#pragma once
#include <string>
#include <set>
#include <vector>
#include <nlohmann/json.hpp>

class User {
public:
    User() = default;
    User(const std::string& name, int rating);
    User(const std::string& name, const std::string& password);

    std::string getName() const;
    int getRating() const;
    void setRating(int newRating);

    void addSolvedProblem(const std::string& problemId);
    bool hasSolvedProblem(const std::string& problemId) const;

    void addTrainingRecord(const std::string& record);
    const std::vector<std::string>& getTrainingHistory() const;

    nlohmann::json toJson() const;
    static User fromJson(const nlohmann::json& j);

    std::string name;
    std::string password;
    int rating = 0;
    std::set<std::string> solvedProblems;
    std::vector<std::string> trainingHistory;
};