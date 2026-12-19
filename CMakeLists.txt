cmake_minimum_required(VERSION 3.16)
project(omniinput VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Extracted vocabulary is Qt-typed (QString / QFlags). Real toolkit-neutrality
# is ROADMAP M3; this target compiles the reference sources as-is.
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

add_library(omniinput STATIC
  btkinputowner.cpp
  btkfocustoken.cpp
)
target_include_directories(omniinput PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(omniinput PUBLIC Qt${QT_VERSION_MAJOR}::Core)

include(CTest)
if(BUILD_TESTING)
  add_executable(omniinput_smoke tests/smoke.cpp)
  target_link_libraries(omniinput_smoke PRIVATE omniinput)
  add_test(NAME smoke COMMAND omniinput_smoke)
endif()
