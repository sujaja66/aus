cmake_minimum_required(VERSION 3.10)
project(MyProject)

# Change from C++11 to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt5Core REQUIRED)
find_package(Qt5Widgets REQUIRED)

include_directories(${Qt5Core_INCLUDE_DIRS} ${Qt5Widgets_INCLUDE_DIRS})
include_directories(include)

add_executable(my_program
 src/main.cpp
 src/utils/Utility.cpp
 src/utils/Filter.cpp
 src/RouterRecord.cpp
 src/DataManager.cpp
)

target_link_libraries(my_program Qt5::Widgets)