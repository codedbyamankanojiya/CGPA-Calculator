#ifndef STORAGEMANAGER_HPP
#define STORAGEMANAGER_HPP

#include "AcademicProfile.hpp"
#include <string>


namespace CGPA {

class StorageManager {
public:
  // Saves the profile to a CSV-like text format
  static bool saveProfile(const AcademicProfile &profile,
                          const std::string &filepath);

  // Loads the profile from the file
  // Returns true if successful, false otherwise
  static bool loadProfile(AcademicProfile &profile,
                          const std::string &filepath);
};

} // namespace CGPA

#endif // STORAGEMANAGER_HPP
