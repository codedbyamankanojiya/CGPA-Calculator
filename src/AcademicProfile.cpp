#include "../include/AcademicProfile.hpp"
#include <cmath>
#include <iomanip>
#include <sstream>


namespace CGPA {

AcademicProfile::AcademicProfile(std::string name)
    : studentName(std::move(name)), targetCGPA(0.0) {}

void AcademicProfile::addSemester(const Semester &semester) {
  semesters.push_back(semester);
}

void AcademicProfile::setTargetCGPA(double target) { targetCGPA = target; }

double AcademicProfile::getTargetCGPA() const { return targetCGPA; }

const std::vector<Semester> &AcademicProfile::getSemesters() const {
  return semesters;
}

std::string AcademicProfile::getStudentName() const { return studentName; }

double AcademicProfile::getTotalCreditsEarned() const {
  double total = 0.0;
  for (const auto &sem : semesters) {
    total += sem.getTotalCredits();
  }
  return total;
}

double AcademicProfile::getCurrentCGPA() const {
  if (semesters.empty())
    return 0.0;

  double totalWeightedPoints = 0.0;
  double totalCredits = 0.0;

  for (const auto &sem : semesters) {
    totalWeightedPoints += sem.getTotalWeightedPoints();
    totalCredits += sem.getTotalCredits();
  }

  if (totalCredits == 0.0)
    return 0.0;
  return totalWeightedPoints / totalCredits;
}

double AcademicProfile::predictRequiredGrades(int semestersRemaining,
                                              double maxScale) const {
  if (semestersRemaining <= 0)
    return 0.0;

  double currentTotalCredits = getTotalCreditsEarned();
  double currentWeightedPoints = 0.0;
  for (const auto &sem : semesters) {
    currentWeightedPoints += sem.getTotalWeightedPoints();
  }

  // Assumption: Future semesters have average credit load similar to past,
  // OR we can default to a standard load (e.g., 15 credits/sem).
  // Let's assume a standard 15 credits per future semester if user doesn't
  // specify.
  double estimatedFutureCredits = semestersRemaining * 15.0; // Heuristic
  if (currentTotalCredits > 0) {
    // Better heuristic: Average credits per existing semester * remaining
    estimatedFutureCredits =
        (currentTotalCredits / semesters.size()) * semestersRemaining;
  }

  double totalProjectedCredits = currentTotalCredits + estimatedFutureCredits;
  double requiredTotalPoints = targetCGPA * totalProjectedCredits;

  double pointsNeeded = requiredTotalPoints - currentWeightedPoints;

  if (pointsNeeded < 0)
    return 0.0; // Already achieved (if continued)

  return pointsNeeded / estimatedFutureCredits;
}

std::string AcademicProfile::checkFeasibility(int semestersRemaining,
                                              double maxScale) const {
  double requiredGPA = predictRequiredGrades(semestersRemaining, maxScale);

  std::stringstream ss;
  ss << std::fixed << std::setprecision(2);

  if (requiredGPA > maxScale) {
    ss << "Warning: Feasibility Alert! You need a GPA of " << requiredGPA
       << " which exceeds the maximum scale of " << maxScale << ".";
    return ss.str();
  } else if (requiredGPA > (maxScale * 0.95)) {
    ss << "Caution: You need a near-perfect GPA of " << requiredGPA
       << " to reach your target.";
    return ss.str();
  } else if (requiredGPA <= 0) {
    return "You are currently above your target CGPA!";
  }

  return "Target is feasible.";
}

} // namespace CGPA
