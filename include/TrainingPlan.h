#pragma once
#include <string>

class TrainingPlan {
public:
    TrainingPlan(const std::string&name, int targetRating, int days);
    std::string getName() const;
    int getTargetRating() const;
    int getDays() const;
    void setTargetRating(int rating);
    void setDays(int days);
private:
    std::string name;
    int targetRating;
    int days;
};