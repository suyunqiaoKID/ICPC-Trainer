#include "TrainingPlan.h"

TrainingPlan::TrainingPlan(const std::string& name, int targetRating, int days)
    : name(name), targetRating(targetRating), days(days) {}

std::string TrainingPlan::getName() const {
    return name;
}

int TrainingPlan::getTargetRating() const {
    return targetRating;
}

int TrainingPlan::getDays() const {
    return days;
}

void TrainingPlan::setTargetRating(int rating) {
    targetRating = rating;
}

void TrainingPlan::setDays(int d) {
    days = d;
}