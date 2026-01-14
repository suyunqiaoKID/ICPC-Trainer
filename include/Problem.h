#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

class Problem {
public:
    Problem(); // 无参构造
    Problem(const std::string& contestId, const std::string& index,
            const std::string& name, int rating, const std::vector<std::string>& tags);

    std::string getId() const;
    std::string getName() const;
    int getRating() const;
    const std::vector<std::string>& getTags() const;

    nlohmann::json toJson() const;
    static Problem fromJson(const nlohmann::json& j);

private:
    std::string contestId;
    std::string index;
    std::string name;
    int rating;
    std::vector<std::string> tags;
};