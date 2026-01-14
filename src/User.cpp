#include "User.h"

User::User(const std::string& name, int rating)
    : name(name), rating(rating) {}

User::User(const std::string& name, const std::string& password)
    : name(name), password(password), rating(0) {}

std::string User::getName() const {
    return name;
}

int User::getRating() const {
    return rating;
}

void User::setRating(int newRating) {
    rating = newRating;
}

void User::addSolvedProblem(const std::string& problemId) {
    solvedProblems.insert(problemId);
}

bool User::hasSolvedProblem(const std::string& problemId) const {
    return solvedProblems.find(problemId) != solvedProblems.end();
}

void User::addTrainingRecord(const std::string& record) {
    trainingHistory.push_back(record);
}

const std::vector<std::string>& User::getTrainingHistory() const {
    return trainingHistory;
}

nlohmann::json User::toJson() const {
    return {
        {"name", name},
        {"password", password},
        {"rating", rating},
        {"solvedProblems", std::vector<std::string>(solvedProblems.begin(), solvedProblems.end())},
        {"trainingHistory", trainingHistory}
    };
}

User User::fromJson(const nlohmann::json& j) {
    User u;
    u.name = j.value("name", "");
    u.password = j.value("password", "");
    u.rating = j.value("rating", 0);

    // solvedProblems: vector<string> -> set<string>
    if (j.contains("solvedProblems") && j["solvedProblems"].is_array()) {
        for (const auto& pid : j["solvedProblems"]) {
            u.solvedProblems.insert(pid.get<std::string>());
        }
    }

    // trainingHistory: vector<string>
    if (j.contains("trainingHistory") && j["trainingHistory"].is_array()) {
        for (const auto& rec : j["trainingHistory"]) {
            u.trainingHistory.push_back(rec.get<std::string>());
        }
    }
    return u;
}