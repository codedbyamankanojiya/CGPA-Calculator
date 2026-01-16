#include "../include/Course.hpp"

namespace CGPA {

    Course::Course(std::string courseName, double creditHours, double grade)
        : name(std::move(courseName)), credits(creditHours), gradePoints(grade) {}

    std::string Course::getName() const {
        return name;
    }

    double Course::getCredits() const {
        return credits;
    }

    double Course::getGradePoints() const {
        return gradePoints;
    }

    double Course::getWeightedPoints() const {
        return credits * gradePoints;
    }

}
