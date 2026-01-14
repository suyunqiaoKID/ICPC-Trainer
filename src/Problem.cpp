#include "Problem.h"

Problem::Problem()
    : contestId(""), index(""), name(""), rating(0), tags() {}

Problem::Problem(const std::string& contestId, const std::string& index,
                 const std::string& name, int rating, const std::vector<std::string>& tags)
    : contestId(contestId), index(index), name(name), rating(rating), tags(tags) {}

std::string Problem::getId() const {
    return contestId + index;
}

std::string Problem::getName() const {
    return name;
}

int Problem::getRating() const {
    return rating;
}

const std::vector<std::string>& Problem::getTags() const {
    return tags;
}

nlohmann::json Problem::toJson() const {
    return {
        {"contestId", contestId},
        {"index", index},
        {"name", name},
        {"rating", rating},
        {"tags", tags}
    };
}

Problem Problem::fromJson(const nlohmann::json& j) {
    return Problem(
        j.at("contestId").get<std::string>(),
        j.at("index").get<std::string>(),
        j.at("name").get<std::string>(),
        j.value("rating", 0),
        j.at("tags").get<std::vector<std::string>>()
    );
}