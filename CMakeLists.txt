cmake_minimum_required(VERSION 3.20)
project(BankingSystem LANGUAGES CXX)

if(NOT MSVC)
    message(FATAL_ERROR "This project currently targets Microsoft Visual C++ (MSVC).")
endif()

add_executable(BankingSystem
    src/main.cpp
)

target_include_directories(BankingSystem PRIVATE include)
target_compile_features(BankingSystem PRIVATE cxx_std_17)

# Runtime data files are expected in the application's working directory.
