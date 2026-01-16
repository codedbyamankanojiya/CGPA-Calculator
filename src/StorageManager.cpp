#include "../include/StorageManager.hpp"
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>


namespace CGPA {

bool StorageManager::saveProfile(const AcademicProfile &profile,
                                 const std::string &filepath) {
  std::ofstream outFile(filepath);
  if (!outFile.is_open())
    return false;

  // Header: PROFILE,StudentName,TargetCGPA
  outFile << "PROFILE," << profile.getStudentName() << ","
          << profile.getTargetCGPA() << "\n";

  // Semesters and Courses
  for (const auto &sem : profile.getSemesters()) {
    outFile << "SEMESTER," << sem.getName() << "\n";
    for (const auto &course : sem.getCourses()) {
      outFile << "COURSE," << course.getName() << "," << course.getCredits()
              << "," << course.getGradePoints() << "\n";
    }
  }

  outFile.close();
  return true;
}

bool StorageManager::loadProfile(AcademicProfile &profile,
                                 const std::string &filepath) {
  std::ifstream inFile(filepath);
  if (!inFile.is_open())
    return false;

  std::string line;
  std::unique_ptr<Semester> currentSem = nullptr;

  while (std::getline(inFile, line)) {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    std::string type;
    if (!std::getline(ss, type, ','))
      continue;

    if (type == "PROFILE") {
      std::string name, targetStr;
      std::getline(ss, name, ',');
      std::getline(ss, targetStr, ',');

      // Note: We can't easily change the name of an existing profile if it's
      // const or fixed, but we can set the target. Creating a new profile here
      // isn't possible as we passed by reference. We assume the caller might
      // validly ignore the name from file if they set it externally, OR we
      // strictly follow the file. For now, we update target.
      try {
        if (!targetStr.empty())
          profile.setTargetCGPA(std::stod(targetStr));
      } catch (...) {
      }
    } else if (type == "SEMESTER") {
      // Initializing new semester, push previous if exists
      if (currentSem) {
        profile.addSemester(*currentSem);
      }

      std::string semName;
      std::getline(ss, semName, ',');
      currentSem = std::make_unique<Semester>(semName);
    } else if (type == "COURSE") {
      if (currentSem) {
        std::string cName, creditStr, gradeStr;
        std::getline(ss, cName, ',');
        std::getline(ss, creditStr, ',');
        std::getline(ss, gradeStr, ',');

        try {
          double credits = std::stod(creditStr);
          double grade = std::stod(gradeStr);
          currentSem->addCourse(Course(cName, credits, grade));
        } catch (...) {
        }
      }
    }
  }

  // Push the last semester
  if (currentSem) {
    profile.addSemester(*currentSem);
  }

  return true;
}
} // namespace CGPA
