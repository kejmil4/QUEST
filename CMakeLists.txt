cmake_minimum_required(VERSION 3.20)
project(QUEST)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Eigen3 REQUIRED)

add_executable(QUEST
        src/main.cpp
        src/Star.cpp
        src/StarCatalog.cpp
        src/CameraModel.cpp
        src/StarMatcher.cpp
        src/QuestSolver.cpp

)

target_link_libraries(QUEST PRIVATE Eigen3::Eigen)