cmake_minimum_required(VERSION 3.16)
project(CasseBriques)

# Définir le standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Trouver SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Inclure les headers
include_directories(include)

# Définir les sources
set(SOURCES
    src/main.cpp
    src/GameObject.cpp
    src/InputManager.cpp
    src/Game.cpp
    src/Canon.cpp
    src/Balle.cpp
    src/Brique.cpp
)

# Créer l'exécutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Lier SFML
target_link_libraries(${PROJECT_NAME} sfml-graphics sfml-window sfml-system)

# Pour Windows - copier les DLLs SFML
if(WIN32)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(SFML_SUFFIX "-d")
    else()
        set(SFML_SUFFIX "")
    endif()
    
    # Copier les DLLs dans le répertoire de sortie
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-graphics${SFML_SUFFIX}> $<TARGET_FILE_DIR:${PROJECT_NAME}>)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-window${SFML_SUFFIX}> $<TARGET_FILE_DIR:${PROJECT_NAME}>)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-system${SFML_SUFFIX}> $<TARGET_FILE_DIR:${PROJECT_NAME}>)
endif()