cmake_minimum_required(VERSION 3.20)
project(uin_salles VERSION 1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uincampus_salles src/Planning.cpp)
target_include_directories(uincampus_salles PUBLIC include)
target_compile_options(uincampus_salles PRIVATE -Wall -Wextra)

add_executable(uin-salles app/main.cpp)
target_link_libraries(uin-salles PRIVATE uincampus_salles)
target_compile_options(uin-salles PRIVATE -Wall -Wextra)

add_executable(uincampus_salles_verification tests/verification.cpp)
target_link_libraries(uincampus_salles_verification PRIVATE uincampus_salles)
target_compile_options(uincampus_salles_verification PRIVATE -Wall -Wextra)
