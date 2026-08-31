cmake_minimum_required(VERSION 3.10)
project(EduLibrary-Management-System)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(src)

# Source files
set(SOURCES
    src/main.cpp
    src/Book.cpp
    src/LibraryManager.cpp
)

# Create executable
add_executable(library_management_system ${SOURCES})

# Optional: Enable compiler warnings
if(MSVC)
    target_compile_options(library_management_system PRIVATE /W4)
else()
    target_compile_options(library_management_system PRIVATE -Wall -Wextra -pedantic)
endif()
