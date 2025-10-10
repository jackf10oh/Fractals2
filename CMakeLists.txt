cmake_minimum_required(VERSION 3.16)
project(Fractals2 LANGUAGES CXX)

# set cxx standard
set(CXX_STANDARD 20)
set(CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")

# adding OpenMP to compiler
find_package(OpenMP REQUIRED)

if(OpenMP_CXX_FOUND)
    message(STATUS "OpenMP found")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

# define the library as fractals2
add_library(fractals2
  INTERFACE
  include/Fractals2/Domain.hpp
  include/Fractals2/Trajectory.hpp
  include/Fractals2/FractalBridge.hpp
  include/Fractals2/FixedFractal.hpp
  include/Fractals2/Solvers/SerialSolver.hpp
  include/Fractals2/Solvers/NaiveSolver.hpp
  include/Fractals2/Solvers/DynamicSolver.hpp
)

target_include_directories(fractals2 
  INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# adding  google test
enable_testing()

#find the gtest library 
find_package(GTest) # won't fail if not found 

if(GTest_FOUND)
  message(STATUS "GTest found: ${GTest_INCLUDE_DIRS}")

  add_executable(tests 
    tests/tests.cpp
  )

  target_link_libraries(tests  
    PRIVATE fractals2 
    PRIVATE GTest::gtest 
    PRIVATE GTest::gtest_main 
    PRIVATE pthread # required by GTest
  )

  include(GoogleTest)
  gtest_discover_tests(tests)

else()
  message(WARNING "GTest not found. Skipping targets.")
endif()
