cmake_minimum_required(VERSION 3.16)

project(C_final_project)

set(CMAKE_CXX_STANDARD 17)

add_executable(C_final_project
        main.cpp
        Fight.cpp
        Fight.h
        Fighter.cpp
        Fighter.h
        FightSimulator.cpp
        FightSimulator.h
        Striker.cpp
        Striker.h
        Grappler.cpp
        Grappler.h
        SaveManager.cpp
        SaveManager.h
        GameManager.cpp
        GameManager.h
)

add_executable(FighterTests
        tests/FighterTests.cpp
        Fighter.cpp
        Striker.cpp
        Grappler.cpp
)

add_executable(StrikerTests
        tests/StrikerTests.cpp
        Fighter.cpp
        Striker.cpp
)

add_executable(GrapplerTests
        tests/GrapplerTests.cpp
        Fighter.cpp
        Grappler.cpp
)

add_executable(SaveManagerTests
        tests/SaveManagerTests.cpp
        SaveManager.cpp
        SaveManager.h
        Fight.cpp
        Fighter.cpp
        Striker.cpp
        Grappler.cpp
)

add_executable(FightSimulatorTests
        tests/FightSimulatorTests.cpp
        FightSimulator.cpp
        Fighter.cpp
        Fight.cpp
)