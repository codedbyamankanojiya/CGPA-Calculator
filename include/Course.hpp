#ifndef COURSE_HPP
#define COURSE_HPP

#include <string>
#include "Utils.hpp"

namespace CGPA {

    class Course {
    private:
        std::string name;
        double credits;
        double gradePoints; // The numeric grade achieved (e.g., 3.7 or 9.0)

    public:
        // Constructor
        Course(std::string courseName, double creditHours, double grade);

        // Getters
        std::string getName() const;
        double getCredits() const;
        double getGradePoints() const;

        // Core Calculation
        double getWeightedPoints() const;
    };

}

#endif // COURSE_HPP
