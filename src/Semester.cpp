#include "../include/Semester.hpp"

namespace CGPA {

Semester::Semester(std::string semesterName) : name(std::move(semesterName)) {}

void Semester::addCourse(const Course &course) { courses.push_back(course); }

double Semester::getGPA() const {
  if (courses.empty())
    return 0.0;

  double totalPoints = getTotalWeightedPoints();
  double totalCredits = getTotalCredits();

  if (totalCredits == 0.0)
    return 0.0;
  return totalPoints / totalCredits;
}

double Semester::getTotalCredits() const {
  double total = 0.0;
  for (const auto &course : courses) {
    total += course.getCredits();
  }
  return total;
}

double Semester::getTotalWeightedPoints() const {
  double total = 0.0;
  for (const auto &course : courses) {
    total += course.getWeightedPoints();
  }
  return total;
}

std::string Semester::getName() const { return name; }

const std::vector<Course> &Semester::getCourses() const { return courses; }

} // namespace CGPA
