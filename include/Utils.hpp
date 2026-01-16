#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <iostream>
#include <limits>

namespace CGPA {

    // Supports different grading scales
    enum class GradeScale {
        SCALE_4_0,
        SCALE_10_0
    };

    struct Utils {
        // Helper to validate input
        static double getValidDouble(const std::string& prompt, double min, double max) {
            double value;
            while (true) {
                std::cout << prompt;
                if (std::cin >> value && value >= min && value <= max) {
                    return value;
                }
                std::cout << "Invalid input. Please enter a value between " << min << " and " << max << ".\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        
        static int getValidInt(const std::string& prompt, int min, int max) {
            int value;
            while (true) {
                std::cout << prompt;
                if (std::cin >> value && value >= min && value <= max) {
                    return value;
                }
                std::cout << "Invalid input. Please enter an integer between " << min << " and " << max << ".\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    };

}

#endif // UTILS_HPP
