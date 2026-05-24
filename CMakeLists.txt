cmake_minimum_required(VERSION 3.23)

set(PROJECT_NAME term4-text)
project(${PROJECT_NAME})

set(application main)
set(library structures)

set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "Config" FORCE)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/structures)

add_subdirectory(main)
add_subdirectory(structures)

# Настройка Google Test (опционально)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gtest/CMakeLists.txt")
    message(STATUS "Google Test найден, добавляем тесты")
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(BUILD_GTEST ON CACHE BOOL "" FORCE)
    add_subdirectory(gtest)
    add_subdirectory(test)
else()
    message(STATUS "Google Test не найден, тесты не будут собраны")
endif()

# Добавляем Qt GUI (опционально, если Qt6 найден)
find_package(Qt6 QUIET COMPONENTS Core Widgets)
if(Qt6_FOUND)
    message(STATUS "Qt6 найден, добавляем Qt GUI")
    add_subdirectory(qt_gui)
else()
    message(STATUS "Qt6 не найден, Qt GUI не будет собран")
endif()