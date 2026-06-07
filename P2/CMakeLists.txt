cmake_minimum_required(VERSION 3.27)
project(P2)

if (WIN32)
    if (MSVC)
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /STACK:16777216") # 16 MB dla MSVC
    else()
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--stack,16777216") # 16 MB dla MinGW
    endif()
endif()

set(CMAKE_CXX_STANDARD 17)

add_executable(P2 src/main.cpp
        src/Graphs/GraphMatrix.cpp
        src/Graphs/GraphMatrix.h
        src/Graphs/GraphList.cpp
        src/Graphs/GraphList.h
        src/MST/MST.cpp
        src/MST/MST.h
        src/Statics/Generation.cpp
        src/Statics/Generation.h
        src/SSSP/SSSP.cpp
        src/SSSP/SSSP.h
        src/MaxFlow/MaxFlow.cpp
        src/MaxFlow/MaxFlow.h
)

set(CMAKE_BUILD_TYPE Release)
