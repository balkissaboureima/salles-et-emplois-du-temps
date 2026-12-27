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

add_library(uin_module
    src/calculs.cpp src/carte_campus.cpp src/creneau.cpp src/csv_edt.cpp
    src/emploi_du_temps.cpp src/etudiant.cpp src/note.cpp src/regles.cpp
    src/saisie.cpp src/salle.cpp src/seance.cpp src/ue.cpp)
target_include_directories(uin_module PUBLIC include)
target_compile_options(uin_module PRIVATE -Wall -Wextra)

add_executable(uin-campus app/main_uin.cpp)
target_link_libraries(uin-campus PRIVATE uin_module)
target_compile_options(uin-campus PRIVATE -Wall -Wextra)

add_executable(test_edt tests/test_edt.cpp)
target_link_libraries(test_edt PRIVATE uin_module)
target_compile_options(test_edt PRIVATE -Wall -Wextra)
