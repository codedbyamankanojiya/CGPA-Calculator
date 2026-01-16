#ifndef SEMESTER_HPP
#define SEMESTER_HPP

#include "Course.hpp"
#include <iostream>
#include <numeric>
#include <string>
#include <vector>


namespace CGPA {

class Semester {
private:
  std::string name;
  std::vector<Course> courses;

public:
  // Constructor
  explicit Semester(std::string semesterName);

  // Core Actions
  void addCourse(const Course &course);

  // Analytics
  double getGPA() const;
  double getTotalCredits() const;
  double getTotalWeightedPoints() const; // Helper for CGPA calculation

  // Getters
  std::string getName() const;
  const std::vector<Course> &getCourses() const;
};

} // namespace CGPA

#endif // SEMESTER_HPP
