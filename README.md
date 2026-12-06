# C-final-project
# UFC fight simulator

## Project Purpose

The UFC Fight Simulator is a C++ application that allows users to simulate fights between UFC fighters. Each fighter has individual attributes, including striking, grappling, defense, health, and stamina, which influence the outcome of a fight. The program allows users to select fighters, simulate fights, view fighter records, view rankings, and access fight history. The project demonstrates object-oriented programming concepts such as inheritance, encapsulation, polymorphism, and smart pointers.

## System Requirements

| Requirement | Version |
|-------------|---------|
| Operating System | Windows 10/11 |
| Compiler | MinGW GCC 15.2.0 |
| C++ Standard | C++17 |
| CMake | 3.16 or higher |
| IDE (Recommended) | CLion 2026.2.1 |
| Version Control | Git |

## Dependencies and Installation

The project uses the C++ Standard Library and does not require additional third-party C++ libraries.

Install Git from https://git-scm.com/downloads.

Install CLion from https://www.jetbrains.com/clion/.

Configure the bundled MinGW compiler and CMake toolchain in CLion.

Verify that the project uses the C++17 standard.

## Cloning the Repository

Open a terminal and run:

- git clone https://github.com/SrijanKumar123/C-final-project.git
- cd C-final-project

## Building the Program

### Using CLion

1. Open CLion.

2. Open the cloned C-final-project folder.

3. Allow CLion to load the CMake project.

4. Select the C_final_project run configuration.

5. Build and run the program.

### Using Command Line

From the root directory of the repository, run:

- cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
- cmake --build build --target C_final_project

The compiler and CMake must be available through the system PATH when using this approach.

## Running the Program

Run the following command from the root directory of the repository using Windows PowerShell:

- .\build\C_final_project.exe

If the project was built using CLion's default Debug configuration, run:

- .\cmake-build-debug\C_final_project.exe

The program should be run from the root directory of the repository to ensure that any relative file paths are resolved correctly.

-----------------------------------------------------------
TODO: 
- Finish Documentation (Comments)
- Remove Magic Numbers ✅
- Need to add Tests ✅
- Change 'Fighter1' in Round Details to instead be Fight NAME !! ✅
- Append LOSSES to Fighter's record  (wins already seem to do so)! ✅

- Finalize README at end
- pull out Saving functions into separate Managers, break up MAIN ✅
- Potential for a Game Manager to isolate running loop methods ✅
- Add Possible virtual dispatch print() to derived Fighter classes ?!  ✅

-----------------------------------------------------------
Possible FUTURE Expansions (if time allows) [add to Presentation]:
- Allow Custom Fighters to be created from Menu
- Learn how to write out to a .csv FILE FORMAT instead of .txt
- Add in a 2v2 FIGHT MODE !!
