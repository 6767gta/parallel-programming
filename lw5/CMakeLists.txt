cmake_minimum_required(VERSION 3.15)

set(CURRENT_TASK_NAME "lw5")
project(${CURRENT_TASK_NAME})

find_package(OpenMP COMPONENTS C CXX REQUIRED)

add_executable("${CURRENT_TASK_NAME}_primes" ${PROJECT_SOURCES} primes.cpp)
add_executable("${CURRENT_TASK_NAME}_pi" ${PROJECT_SOURCES} pi.cpp)

FIND_PACKAGE(OpenMP)
      if(OPENMP_FOUND)
         message("OPENMP FOUND")
         set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
         set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
         set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
      endif()
     include_directories(SYSTEM ${OpenMP_INCLUDE_PATH})