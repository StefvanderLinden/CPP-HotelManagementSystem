# minimum version of cmake
cmake_minimum_required(VERSION 3.10)

# project name and language
project(MolvenoResort LANGUAGES CXX)

# cpp language version
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_WIN32_WINNT=0x0B00")

# get all sources
file(GLOB_RECURSE SOURCES "src/*.cpp")

# target executable
add_executable(${CMAKE_PROJECT_NAME} ${SOURCES})

# include own headers
target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC 
    include
    external
)

# Only link ws2_32 and wsock32 if compiling on a Windows environment
if(WIN32)
    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE ws2_32 wsock32)
endif()

# ignore time thread warnings (not that important)
if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()