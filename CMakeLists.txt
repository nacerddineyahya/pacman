cmake_minimum_required(VERSION 3.21)
project(pacman VERSION 1.0.0 LANGUAGES C)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Avec -DPACMAN_STATIC=ON, l'exécutable fonctionne seul, sans SDL3.dll.
option(PACMAN_STATIC "Intégrer SDL3 à l'exécutable" OFF)

find_package(SDL3 3.4 REQUIRED CONFIG)

add_executable(pacman
    src/core/integration.c
    src/core/embedded.c
    src/core/score.c
    src/core/sound.c
    src/ghost/ghost.c
    src/map/fruit.c
    src/map/maps.c
    src/menu/menu.c
    src/player/pacman.c
)

# Sous Windows, lance le jeu sans ouvrir de console.
set_target_properties(pacman PROPERTIES WIN32_EXECUTABLE ON)

target_include_directories(pacman PRIVATE include)
target_compile_options(pacman PRIVATE -Wall -Wextra)

if(PACMAN_STATIC)
    target_link_libraries(pacman PRIVATE SDL3::SDL3-static)
    target_link_options(pacman PRIVATE -static)
else()
    target_link_libraries(pacman PRIVATE SDL3::SDL3)
endif()

# Les images sont intégrées à l'exécutable avec #embed :
# il faut recompiler embedded.c quand l'une d'elles change.
file(GLOB PACMAN_ASSETS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/assets/*.png)
set_source_files_properties(src/core/embedded.c PROPERTIES OBJECT_DEPENDS "${PACMAN_ASSETS}")

# Sous Windows, copie SDL3.dll à côté de l'exécutable.
if(WIN32 AND NOT PACMAN_STATIC)
    add_custom_command(TARGET pacman POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:pacman>)
endif()
