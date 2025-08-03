cmake_minimum_required(VERSION 3.10.0)
project(gmtk2025 VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address")

add_executable(gmtk2025 main.c space/object.c space/universe.c space/ship.c space/earth.c shooter/battleground.c shooter/fighter.c shooter/projectile.c shooter/alien.c space/horde.c space/hypotf.c space/station.c gfx/create_textures.c gfx/explosion.c sound.c)
target_include_directories(gmtk2025 PRIVATE "./")

if(DEFINED WIN32)
include(FindPkgConfig)
pkg_search_module(SDL3 REQUIRED sdl3)
target_link_libraries(gmtk2025 PRIVATE ${SDL3_LIBRARIES})
else()
find_package(SDL3 REQUIRED)
target_link_libraries(gmtk2025 PRIVATE SDL3::SDL3)
endif()
