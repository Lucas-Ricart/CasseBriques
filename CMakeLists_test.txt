cmake_minimum_required(VERSION 3.16)
project(TestGameObject)

# Définir le standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Trouver SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Inclure les headers
include_directories(include)

# Test simple pour GameObject seulement
set(SOURCES_TEST
    src/main.cpp
    src/GameObject.cpp
)

# Créer l'exécutable de test
add_executable(test_gameobject ${SOURCES_TEST})

# Lier SFML
target_link_libraries(test_gameobject sfml-graphics sfml-window sfml-system)