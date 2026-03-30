cmake_minimum_required(VERSION 3.14)
project(password-generator
    VERSION 1.0.0
    DESCRIPTION "A secure and customizable password generator"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─── Main Executable ────────────────────────────────────────────
add_executable(passgen
    src/main.cpp
    src/password_generator.cpp
)

target_include_directories(passgen PRIVATE include)

# ─── Compiler Warnings ──────────────────────────────────────────
if(MSVC)
    target_compile_options(passgen PRIVATE /W4)
else()
    target_compile_options(passgen PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ─── Install ────────────────────────────────────────────────────
install(TARGETS passgen DESTINATION bin)
