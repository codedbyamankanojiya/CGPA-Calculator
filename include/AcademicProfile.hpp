#ifndef ACADEMICPROFILE_HPP
#define ACADEMICPROFILE_HPP

#include "Semester.hpp"
#include <string>
#include <vector>

namespace CGPA {

class AcademicProfile {
private:
  std::string studentName;
  std::vector<Semester> semesters;
  double targetCGPA;

public:
  // Constructor
  explicit AcademicProfile(std::string name);

  // Management
  void addSemester(const Semester &semester);
  void setTargetCGPA(double target);
  double getTargetCGPA() const;
  const std::vector<Semester> &getSemesters() const;
  std::string getStudentName() const;

  // Core Analytics
  double getCurrentCGPA() const;
  double getTotalCreditsEarned() const;

  // The "Roadmap Engine"
  // Returns the required GPA per remaining semester to hit target.
  // Returns -1.0 if impossible (e.g. > max scale validity check)
  double predictRequiredGrades(int semestersRemaining,
                               double maxScale = 4.0) const;

  // Feasibility Check
  // Returns warnings if goal is unrealistic
  std::string checkFeasibility(int semestersRemaining,
                               double maxScale = 4.0) const;
};

} // namespace CGPA

#endif // ACADEMICPROFILE_HPP
