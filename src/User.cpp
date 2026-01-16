#include "User.h"

User::User(const std::string& username, int rating)
    : username(username), rating(rating) {}

User::User(const std::string& username, const std::string& password)
    : username(username), password(password), rating(0) {}

std::string User::getUsername() const {
    return username;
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

// 新增：加减分历史
void User::addRatingChangeRecord(const std::string& record) {
    ratingChangeHistory.push_back(record);
}

const std::vector<std::string>& User::getRatingChangeHistory() const {
    return ratingChangeHistory;
}

nlohmann::json User::toJson() const {
    return {
        {"username", username},
        {"password", password},
        {"rating", rating},
        {"solvedProblems", std::vector<std::string>(solvedProblems.begin(), solvedProblems.end())},
        {"trainingHistory", trainingHistory},
        {"ratingChangeHistory", ratingChangeHistory} // 新增
    };
}

User User::fromJson(const nlohmann::json& j) {
    User u;
    u.username = j.value("username", "");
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

    // ratingChangeHistory: vector<string>
    if (j.contains("ratingChangeHistory") && j["ratingChangeHistory"].is_array()) {
        for (const auto& rec : j["ratingChangeHistory"]) {
            u.ratingChangeHistory.push_back(rec.get<std::string>());
        }
    }
    return u;
}