# 🎓 CGPA & Academic Roadmap Calculator

> A high-performance, robust C++ tool for academic tracking and grade prediction.

![C++](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg) ![License](https://img.shields.io/badge/License-MIT-green.svg) ![Build](https://img.shields.io/badge/Build-Passing-brightgreen.svg)

## 📖 Overview

The **CGPA & Academic Roadmap Calculator** is a professional-grade Command Line Interface (CLI) application designed to help students manage their academic trajectory. Unlike simple calculators, this tool acts as an intelligent academic advisor—predicting exactly what performance is required in future semesters to achieve a target CGPA.

Built with **Modern C++ (C++17)**, it emphasizes clean architecture, memory safety, and robust error handling.

## ✨ Key Features

- **📊 Smart Dashboard**: visualizes your current academic standing (CGPA), credits earned, and semester-wise performance trends.
- **🔮 Predictive Engine**: Input your target CGPA, and the system calculates the precise GPA needed per remaining semester to reach it.
- **🚨 Feasibility Analysis**: The system performs sanity checks. If your goal requires a mathematically impossible GPA (e.g., 11.0/10.0), it warns you immediately.
- **💾 Auto-Persistence**: all data is automatically saved to local storage (`data/profile.csv`), so you never lose your progress.
- **🛡️ Robustness**: Features auto-recovery mechanics that detect and repair missing data directories on startup.
- **🚀 Portable**: Works out-of-the-box on Windows (and easily adaptable for Linux/macOS).

## 🛠️ Technology Stack

- **Language**: C++17 Standard
- **Architecture**: Modular Object-Oriented Design (Separation of Concerns)
- **Data Storage**: Custom CSV-based persistence layer
- **Interface**: Intertactive ASCII-driven CLI

## 🚀 Installation & Setup

### Prerequisites
- A C++ Compiler (GCC via MinGW recommended for Windows)

### 1. Clone or Download
Ensure the project files are in a local directory, e.g., `D:\Projects\C++ Projects\CGPACalculator`.

### 2. Build the Project
We provide a one-click build script for Windows.
1. Open your terminal in the project folder.
2. Run the build script:
   ```powershell
   .\build.bat
   ```
   *This will compile the source code and generate an executable in the `bin/` folder.*

### 3. Run the Application
Start the calculator:
```powershell
.\bin\CGPACalculator.exe
```

## 🎮 Usage Guide

1.  **Student Profile**: On first run, enter your name to initialize your profile.
2.  **Add Data**: Select `Option 1` to record past semesters and course grades.
3.  **Set a Goal**: Select `Option 2` to define your target CGPA (e.g., 9.0 or 3.8).
4.  **Generate Roadmap**: Select `Option 3`. The system will tell you exactly what GPA you need in your remaining semesters.
    *   *Example*: "You need a 9.2 GPA per semester for the next 3 semesters to reach 9.0."
5.  **Save & Exit**: Your data saves automatically when you use the Save option or verify via `profile.csv`.

## 📂 Project Structure

```
CGPACalculator/
├── bin/                # Compiled executables
├── data/               # Persistent storage (profile.csv)
├── include/            # C++ Header files (.hpp)
├── src/                # C++ Source files (.cpp)
├── build.bat           # Build automation script
└── README.md           # Documentation
```

## 🤝 Contributing

Contributions are welcome! Please follow the standard "Fork-and-Pull" workflow. Ensure you adhere to the **C++17** standard and maintain the existing coding style.

## 📄 License

This project is open-source and available under the [MIT License](LICENSE).

Created with ❤️ by [Aman Kanojiya](https://github.com/codedbyamankanojiya).