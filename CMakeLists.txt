cmake_minimum_required(VERSION 3.16)
project(omniinput VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Arbitrator (M1): toolkit-neutral, standard C++17 only — always built,
# always tested. See btkinputarbitrator.h and CONSENSUS.md (Q1 ruling:
# neutral core + thin adapters).
add_library(omniinput_arbitrator STATIC
  btkinputarbitrator.cpp
)
target_include_directories(omniinput_arbitrator PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# M0 vocabulary: extracted Qt-typed sources, compiled as-is when Qt is
# available. Qt is OPTIONAL since 0.2.0 so the neutral core and its
# tests build on machines without Qt (the Dec 18 TODO blocker); the
# vocabulary target and the Qt adapters build whenever Qt is found.
find_package(Qt6 COMPONENTS Core QUIET)
if(Qt6_FOUND)
  set(OMNI_QT_MAJOR 6)
else()
  find_package(Qt5 COMPONENTS Core QUIET)
  if(Qt5_FOUND)
    set(OMNI_QT_MAJOR 5)
  endif()
endif()
if(OMNI_QT_MAJOR)
  add_library(omniinput STATIC
    btkinputowner.cpp
    btkfocustoken.cpp
    btkqtadapters.cpp
  )
  target_include_directories(omniinput PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(omniinput PUBLIC Qt${OMNI_QT_MAJOR}::Core omniinput_arbitrator)
else()
  message(STATUS "Qt not found: vocabulary library and Qt adapters skipped; arbitrator core still builds")
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(omniinput_arbitrator_tests tests/arbitrator_tests.cpp)
  target_link_libraries(omniinput_arbitrator_tests PRIVATE omniinput_arbitrator)
  add_test(NAME arbitrator_tests COMMAND omniinput_arbitrator_tests)
  if(OMNI_QT_MAJOR)
    add_executable(omniinput_smoke tests/smoke.cpp)
    target_link_libraries(omniinput_smoke PRIVATE omniinput)
    add_test(NAME smoke COMMAND omniinput_smoke)
  endif()
endif()
