cmake_minimum_required(VERSION 3.27)
project(P1)

if (WIN32)
    if (MSVC)
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /STACK:16777216") # 16 MB dla MSVC
    else()
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--stack,16777216") # 16 MB dla MinGW
    endif()
endif()

set(CMAKE_CXX_STANDARD 17)

add_executable(P1 src/main.cpp
        src/ArrayHandlers/ArrayGenerator.cpp
        src/ArrayHandlers/ArrayGenerator.h
        src/ArrayHandlers/ArrayManager.cpp
        src/ArrayHandlers/ArrayManager.h
        src/Sort/SortManager.cpp
        src/Sort/SortManager.h
        src/Sort/Algorithms/InsertionSort.cpp
        src/Sort/Algorithms/InsertionSort.h
        src/Sort/Algorithms/HeapSort.cpp
        src/Sort/Algorithms/HeapSort.h
        src/Sort/Algorithms/ShellSort.cpp
        src/Sort/Algorithms/ShellSort.h
        src/Sort/Algorithms/QuickSort.cpp
        src/Sort/Algorithms/QuickSort.h
)

set(CMAKE_BUILD_TYPE Release)
