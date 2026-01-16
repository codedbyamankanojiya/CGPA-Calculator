#include "../include/AcademicProfile.hpp"
#include "../include/StorageManager.hpp"
#include "../include/Utils.hpp"
#include <iomanip>
#include <iostream>
#include <limits>

using namespace CGPA;

void clearScreen() {
// Simple ASCII clear for Windows/Unix
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void printHeader() {
  std::cout << "==========================================\n";
  std::cout << "   CGPA & ACADEMIC ROADMAP CALCULATOR     \n";
  std::cout << "==========================================\n";
}

void displayDashboard(const AcademicProfile &profile) {
  printHeader();
  std::cout << "Student: " << profile.getStudentName() << "\n";
  std::cout << "Current CGPA: " << std::fixed << std::setprecision(2)
            << profile.getCurrentCGPA() << "\n";
  std::cout << "Target CGPA : " << profile.getTargetCGPA() << "\n";
  std::cout << "Credits Earned: " << profile.getTotalCreditsEarned() << "\n";

  // Enhancement: Show recent semester trends
  if (!profile.getSemesters().empty()) {
    std::cout << "\n--- Semester Breakdown ---\n";
    for (const auto &sem : profile.getSemesters()) {
      std::cout << "  " << std::left << std::setw(15) << sem.getName()
                << " GPA: " << sem.getGPA() << "\n";
    }
  }
  std::cout << "------------------------------------------\n";
}

void addSemesterFlow(AcademicProfile &profile) {
  std::string semName;
  std::cout << "Enter Semester Name (e.g., 'Fall 2024'): ";
  std::cin.ignore();
  std::getline(std::cin, semName);

  Semester newSem(semName);

  char addMore = 'y';
  while (addMore == 'y' || addMore == 'Y') {
    std::string cName;
    std::cout << "  Enter Course Name: ";
    // std::cin.ignore(); // Be careful with mixing >> and getline
    if (std::cin.peek() == '\n')
      std::cin.ignore();
    std::getline(std::cin, cName);

    double credits =
        Utils::getValidDouble("  Enter Credits (0.5 - 10.0): ", 0.5, 10.0);
    double grade =
        Utils::getValidDouble("  Enter Grade Points (0.0 - 10.0): ", 0.0, 10.0);

    newSem.addCourse(Course(cName, credits, grade));

    std::cout << "  Add another course? (y/n): ";
    std::cin >> addMore;
  }

  profile.addSemester(newSem);
  std::cout << "Semester added successfully!\n";
  system("pause");
}

void predictionFlow(const AcademicProfile &profile) {
  if (profile.getTargetCGPA() <= 0.001) {
    std::cout << "Please set a Target CGPA first.\n";
    system("pause");
    return;
  }

  int remaining = Utils::getValidInt("Enter semesters remaining: ", 1, 20);

  double req = profile.predictRequiredGrades(remaining);
  std::string feasibility =
      profile.checkFeasibility(remaining, 10.0); // Assuming 10.0 scale for now

  std::cout << "\n--- ROADMAP PREDICTION ---\n";
  std::cout << "Required GPA per semester: " << req << "\n";
  std::cout << "Analysis: " << feasibility << "\n";
  system("pause");
}

int main() {
// Ensure data directory exists
#ifdef _WIN32
  system("if not exist data mkdir data");
#else
  system("mkdir -p data");
#endif

  std::string name;
  std::cout << "Enter Student Name: ";
  std::getline(std::cin, name);

  AcademicProfile profile(name);
  std::string saveFile = "data/profile.csv";

  // Auto-load if exists
  StorageManager::loadProfile(profile, saveFile);

  bool running = true;
  while (running) {
    clearScreen();
    displayDashboard(profile);

    std::cout << "1. Add Semester & Courses\n";
    std::cout << "2. Set Target CGPA\n";
    std::cout << "3. View Full Roadmap (Predict)\n";
    std::cout << "4. Save Profile\n";
    std::cout << "5. Exit\n";
    std::cout << "Selection: ";

    int choice;
    std::cin >> choice;

    switch (choice) {
    case 1:
      addSemesterFlow(profile);
      break;
    case 2: {
      double target = Utils::getValidDouble("Enter Target CGPA: ", 0.0, 10.0);
      profile.setTargetCGPA(target);
      break;
    }
    case 3:
      predictionFlow(profile);
      break;
    case 4:
      if (StorageManager::saveProfile(profile, saveFile))
        std::cout << "Saved to " << saveFile << "\n";
      else
        std::cout << "Error saving file.\n";
      system("pause");
      break;
    case 5:
      running = false;
      break;
    default:
      break;
    }
  }

  return 0;
}
