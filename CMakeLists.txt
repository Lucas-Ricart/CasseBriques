cmake_minimum_required(VERSION 3.16)
project(CasseBriques)

# Spécifier le standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Inclure le répertoire des headers
include_directories(include)

# Sources
set(SOURCES
    src/main.cpp
    src/GameObject.cpp
    src/InputManager.cpp
    src/Canon.cpp
    src/Brique.cpp
    src/NiveauManager.cpp
    src/SystemeParticules.cpp
    src/AssetManager.cpp
    src/Game.cpp
)

# Créer l'exécutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Configuration pour Windows
if(WIN32)
    # Trouver SFML
    set(SFML_DIR "C:/SFML-2.6.1/lib/cmake/SFML" CACHE PATH "SFML directory")
    find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED)
    
    # Lier SFML
    target_link_libraries(${PROJECT_NAME} sfml-graphics sfml-audio sfml-window sfml-system)
    
    # Copier les DLLs SFML dans le répertoire de sortie
    if(SFML_FOUND)
        set(SFML_DLL_DIR "C:/SFML-2.6.1/bin")
        if(EXISTS ${SFML_DLL_DIR})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${SFML_DLL_DIR} $<TARGET_FILE_DIR:${PROJECT_NAME}>
                COMMENT "Copying SFML DLLs")
        endif()
    endif()
    
# Configuration pour Linux
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SFML2 REQUIRED sfml-graphics>=2.5 sfml-audio>=2.5 sfml-window>=2.5 sfml-system>=2.5)
    
    # Inclure les headers SFML
    target_include_directories(${PROJECT_NAME} PRIVATE ${SFML2_INCLUDE_DIRS})
    
    # Lier les bibliothèques SFML
    target_link_libraries(${PROJECT_NAME} ${SFML2_LIBRARIES})
    
    # Répertoires des bibliothèques
    target_link_directories(${PROJECT_NAME} PRIVATE ${SFML2_LIBRARY_DIRS})
    
    # Flags de compilation
    target_compile_options(${PROJECT_NAME} PRIVATE ${SFML2_CFLAGS_OTHER})
endif()

# Configuration Debug/Release
set_target_properties(${PROJECT_NAME} PROPERTIES
    DEBUG_POSTFIX "_debug"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin/debug
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin/release
)

# Messages informatifs
message(STATUS "Configuration CMake pour CasseBriques")
message(STATUS "Standard C++: ${CMAKE_CXX_STANDARD}")
message(STATUS "Système: ${CMAKE_SYSTEM_NAME}")

# Options de compilation additionnelles
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

# Créer les répertoires de sortie
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/debug)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/release)