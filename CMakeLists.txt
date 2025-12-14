cmake_minimum_required(VERSION 3.16)
project(CasseBriques)

# Spécifier le standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Inclure les headers de ton projet
include_directories(include)

# Sources organisées par modules
set(SOURCES
    # Main
    src/main.cpp
    
    # Core
    src/Core/GameObject.cpp
    src/Core/CollisionDetector.cpp
    src/Core/InputManager.cpp
    
    # Managers
    src/Managers/AssetManager.cpp
    src/Managers/LevelManager.cpp
    src/Managers/ParticleSystem.cpp
    src/Managers/HighScoreManager.cpp
    
    # UI
    src/UI/Button.cpp
    src/UI/NameEntryMenu.cpp
    
    # Entities
    src/Entities/Paddle.cpp
    src/Entities/Ball.cpp
    src/Entities/Brick.cpp
    src/Entities/PowerUp.cpp
    
    # Game
    src/Game/CasseBriquesGame.cpp
)

# Créer l'exécutable
add_executable(${PROJECT_NAME} ${SOURCES})

# ==========================================
# CONFIGURATION SFML PERSONNALISÉE
# ==========================================
set(SFML_ROOT "C:/msys64/home/lrica/SFML-2.6.2")
set(SFML_INCLUDE "${SFML_ROOT}/include")
set(SFML_LIB "${SFML_ROOT}/lib")
set(SFML_BIN "${SFML_ROOT}/bin")

# Vérifier que SFML existe
if(NOT EXISTS ${SFML_ROOT})
    message(FATAL_ERROR "SFML not found at ${SFML_ROOT}")
endif()

# Inclure SFML
target_include_directories(${PROJECT_NAME} PRIVATE ${SFML_INCLUDE})

# Déterminer si on est en mode Debug ou Release
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(SFML_SUFFIX "-d")
else()
    set(SFML_SUFFIX "")
endif()

# Lier les bibliothèques SFML
target_link_libraries(${PROJECT_NAME} 
    "${SFML_LIB}/libsfml-graphics${SFML_SUFFIX}.a"
    "${SFML_LIB}/libsfml-window${SFML_SUFFIX}.a"
    "${SFML_LIB}/libsfml-system${SFML_SUFFIX}.a"
    "${SFML_LIB}/libsfml-audio${SFML_SUFFIX}.a"
)

# Copier les DLLs SFML dans le répertoire de sortie
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${SFML_BIN}"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    COMMENT "Copying SFML DLLs from ${SFML_BIN}"
)

# Configuration Debug/Release
set_target_properties(${PROJECT_NAME} PROPERTIES
    DEBUG_POSTFIX "_debug"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin/debug
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin/release
)

# Options de compilation
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
elseif(MINGW)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
    # Lier les bibliothèques système Windows nécessaires
    target_link_libraries(${PROJECT_NAME} 
        winmm      # Pour le multimedia
        opengl32   # Pour OpenGL
        gdi32      # Pour GDI
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

# Créer les répertoires de sortie
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/debug)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/release)

# Optionnel: Copier les assets
if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMENT "Copying assets folder"
    )
endif()

# Messages informatifs
message(STATUS "===========================================")
message(STATUS "Configuration CasseBriques")
message(STATUS "===========================================")
message(STATUS "Standard C++: ${CMAKE_CXX_STANDARD}")
message(STATUS "Système: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Compilateur: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "SFML Root: ${SFML_ROOT}")
message(STATUS "SFML Include: ${SFML_INCLUDE}")
message(STATUS "SFML Lib: ${SFML_LIB}")
message(STATUS "SFML Bin: ${SFML_BIN}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "===========================================")
message(STATUS "Fichiers sources:")
foreach(SOURCE ${SOURCES})
    message(STATUS "  - ${SOURCE}")
endforeach()
message(STATUS "===========================================")
message(STATUS "Pour compiler:")
message(STATUS "  cd build")
message(STATUS "  cmake .. -G \"MinGW Makefiles\"")
message(STATUS "  cmake --build .")
message(STATUS "===========================================")