#include "ProblemManager.h"
#include <fstream>
#include <nlohmann/json.hpp>

void ProblemManager::addProblem(const Problem& problem) {
    problems.push_back(problem);
}

const std::vector<Problem>& ProblemManager::getAllProblems() const {
    return problems;
}

std::vector<Problem> ProblemManager::filterByRating(int minRating, int maxRating) const {
    std::vector<Problem> result;
    for (const auto& p : problems) {
        if (p.getRating() >= minRating && p.getRating() <= maxRating) {
            result.push_back(p);
        }
    }
    return result;
}

std::vector<Problem> ProblemManager::filterByTag(const std::string& tag) const {
    std::vector<Problem> result;
    for (const auto& p : problems) {
        for (const auto& t : p.getTags()) {
            if (t == tag) {
                result.push_back(p);
                break;
            }
        }
    }
    return result;
}

void ProblemManager::saveToFile(const std::string& filename) const {
    nlohmann::json j;
    for (const auto& p : problems) {
        j.push_back(p.toJson());
    }
    std::ofstream ofs(filename);
    ofs << j.dump(4);
}

void ProblemManager::loadFromFile(const std::string& filename) {
    problems.clear();
    std::ifstream ifs(filename);
    if (!ifs) return;
    nlohmann::json j;
    ifs >> j;
    for (const auto& item : j) {
        problems.push_back(Problem::fromJson(item));
    }
}

nlohmann::json ProblemManager::getProblems(const nlohmann::json& filter) const {
    int minRating = filter.value("minRating", 0);
    int maxRating = filter.value("maxRating", 5000);
    std::string tag = filter.value("tag", "");
    nlohmann::json result = nlohmann::json::array();
    for (const auto& p : problems) {
        if (p.getRating() >= minRating && p.getRating() <= maxRating) {
            if (tag.empty() || std::find(p.getTags().begin(), p.getTags().end(), tag) != p.getTags().end()) {
                result.push_back(p.toJson());
            }
        }
    }
    return result;
}

void ProblemManager::setProblems(const std::vector<Problem>& problems) {
    this->problems = problems;
}