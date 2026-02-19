cmake_minimum_required(VERSION 3.28)
project(DisciplineMonitor VERSION 0.1 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

# Disable C++ modules / dependency scanning (prevents -fmodules-ts / -fdeps-format flags)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_MODULE_STD OFF)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)  # gives -std=gnu++26 with GCC

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(discipline
  src/main.cpp
  src/core/storage.cpp
  src/core/scoring.cpp
  src/core/WeekScoring.cpp
)

add_executable(discipline_gui
  src/gui/main_gui.cpp
  src/gui/MainWindow.cpp
  src/gui/MainWindow.hpp

  # core
  src/core/storage.cpp
  src/core/scoring.cpp
  src/core/WeekScoring.cpp
)

target_include_directories(discipline_gui PRIVATE src)
target_link_libraries(discipline_gui PRIVATE Qt6::Widgets)



if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_compile_options(discipline PRIVATE
    -Wall -Wextra -Wpedantic
    -Wconversion -Wsign-conversion
    -Wshadow -Wnull-dereference
  )
endif()
