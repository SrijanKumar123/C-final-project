# C-final-project: UFC Fight Simulator
Authors: Josiah Mathews, Srijan Kumar, Benjamin Randolph

## Project Purpose

The UFC Fight Simulator is a C++ application that allows users to simulate fights between UFC fighters. Each fighter has individual attributes, including striking, grappling, defense, health, and stamina, which influence the outcome of a fight. The program allows users to select fighters, simulate fights, view fighter records, view rankings, and access fight history. The project demonstrates object-oriented programming concepts such as inheritance, encapsulation, polymorphism, and smart pointers.

## Project Architecture

The application is organized into three layers:

- **Application & UI (`main.cpp`, `GameManager`):** Manages the console menu loop, input validation via `getline()`, formatted roster/history/ranking displays, and fighter roster ownership (`std::vector<std::unique_ptr<Fighter>>`).
- **Simulation & Persistence (`FightSimulator`, `SaveManager`):** `FightSimulator` runs round-by-round combat using polymorphic fighter behavior, while `SaveManager` provides static-only file I/O, `<filesystem>` path formatting/validation, and atomic save-file loading.
- **Core Domain (`Fighter`, `Striker`, `Grappler`, `Fight`):** Models fighter attributes, win-loss records, subclass strike tendencies, and fight history records.

## Fighter Types

The simulator includes 3 fighter types:
- **Fighter:** A regular fighter with standard striking, grappling, and defensive attributes.
- **Striker:** A specialized fighter class with a special striking attack and higher strike tendency.
- **Grappler:** A specialized fighter class with a special grappling attack and higher grappling tendency.

The `Striker` and `Grappler` classes inherit common attributes and functionality from the `Fighter` class.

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

- Install Git from https://git-scm.com/downloads.
- Install CLion from https://www.jetbrains.com/clion/.
- Configure the bundled MinGW compiler and CMake toolchain in CLion.
- Verify that the project uses the C++17 standard.

## Cloning the Repository

Open a terminal and run:

```bash
git clone [https://github.com/SrijanKumar123/C-final-project.git](https://github.com/SrijanKumar123/C-final-project.git)
cd C-final-project
```

## Building the Program

### Using CLion

1. Open CLion.
2. Open the cloned `C-final-project` folder.
3. Allow CLion to load the CMake project.
4. Select the `C_final_project` run configuration.
5. Build and run the program.

### Using Command Line

From the root directory of the repository, run:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target C_final_project
```

The compiler and CMake must be available through the system PATH when using this approach.

## Running the Program

Run the following command from the root directory of the repository using Windows PowerShell:

```powershell
.\build\C_final_project.exe
```

If the project was built using CLion's default Debug configuration, run:

```powershell
.\cmake-build-debug\C_final_project.exe
```

The program should be run from the root directory of the repository to ensure that any relative file paths are resolved correctly.

## How to Use the Program

1. Launch the UFC Fight Simulator.
2. View the available options in the main menu (1–7).
3. Use the default roster that loads automatically, or load a previously saved game.
4. Display the available fighters and their attributes.
5. Select two different fighters using their corresponding numbers.
6. Select the number of rounds for the fight (3 or 5 rounds).
7. Allow the simulator to determine the outcome.
8. View the fight result, updated fighter records, rankings, and fight history.
9. Use the Save Game option to save your current progress (press Enter to use the default `savegame.txt`, or enter a custom filename/path).
10. Return to the main menu to simulate additional fights or exit the program.
11. Use the Load Game option to restore previously saved progress.

## Save File Format

Save files use a plain-text, bar-delimited (`|`) format split into `[FIGHTERS]` and `[HISTORY]` sections:

```text
[FIGHTERS]
Striker|Alex Pereira|95|90|89|2|1
Grappler|Islam Makhachev|85|98|95|3|0
[HISTORY]
0|1|3|0|KO
```

- **`[FIGHTERS]` fields:** `Type|Name|Striking|Grappling|Defense|Wins|Losses`
- **`[HISTORY]` fields:** `Fighter1Id|Fighter2Id|Round|WinnerId|Result`
- **Rollback safety:** `SaveManager::loadSaveFile()` parses and validates the entire file into temporary containers before committing changes, preserving the current game state if a file is missing or corrupted.

## Running Automated Tests

The project includes automated unit tests across 5 standalone `<cassert>` test suites defined in `CMakeLists.txt`:

- `FighterTests`
- `StrikerTests`
- `GrapplerTests`
- `FightSimulatorTests`
- `SaveManagerTests`

In CLion, select any test target from the run configuration dropdown and run it. From the command line, build and run all suites with:

```powershell
cmake --build build --target FighterTests StrikerTests GrapplerTests FightSimulatorTests SaveManagerTests
.\build\FighterTests.exe
.\build\StrikerTests.exe
.\build\GrapplerTests.exe
.\build\FightSimulatorTests.exe
.\build\SaveManagerTests.exe
```

## Memory Diagnostics

Because MinGW GCC on Windows does not bundle AddressSanitizer (`libasan`), runtime memory diagnostics were executed in WSL (Ubuntu) using Linux `g++` with AddressSanitizer and Valgrind across the full application and test suites:

```bash
# AddressSanitizer
g++ -std=c++17 -g -fsanitize=address main.cpp Fight.cpp Fighter.cpp FightSimulator.cpp GameManager.cpp Grappler.cpp SaveManager.cpp Striker.cpp -o /tmp/ufc_asan && /tmp/ufc_asan

# Valgrind
g++ -std=c++17 -g main.cpp Fight.cpp Fighter.cpp FightSimulator.cpp GameManager.cpp Grappler.cpp SaveManager.cpp Striker.cpp -o /tmp/ufc_vg && valgrind --leak-check=full /tmp/ufc_vg
```

All checked runs exited cleanly with ZERO memory leaks and ZERO memory errors.

## Known Limitations

- The simulator simplifies real-world UFC combat mechanics.
- Fighter attributes are manually assigned rather than retrieved from live UFC statistics.
- Fight outcomes involve randomness and may differ between simulations.
- The program uses a text-based interface rather than a graphical user interface.

## AI Use Log

| Name | Chatbot Name | How It Was Used |
|------|--------------|-----------------|
| Srijan | ChatGPT | Understand unfamiliar C++ concepts, troubleshoot compilation errors, develop unit tests (via `<cassert>`), and improve project documentation. |
| Ben | ChatGPT | Code documentation, writing test cases, and explaining concepts that I was unfamiliar with. |
| Josiah | Gemini | Prompted while troubleshooting I/O issues with `cin >>`. Migrated input to `getline()` instead, which solved the input issues I found while manually testing. Also needed to find the best way to work with file paths, leading to `<filesystem>` library use. Assisted with setting up WSL to run AddressSanitizer and Valgrind for memory diagnostics, and ran a final sweep to identify magic numbers and dead code. |

Notice we each experimented with different generative tools/models to enhance our knowledge acquisition of C++. This helped in the specific scenarios we listed above.