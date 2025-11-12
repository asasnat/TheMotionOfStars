cmake_minimum_required(VERSION 3.10.0)
project(gmtk2025 VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address")

add_executable(gmtk2025 main.c space/object.c space/universe.c space/ship.c space/earth.c shooter/battleground.c shooter/fighter.c shooter/projectile.c shooter/alien.c space/horde.c space/hypotf.c space/station.c gfx/create_textures.c gfx/explosion.c sound.c)

#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address")
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=undefined")

if(CMAKE_C_FLAGS EQUAL "Release")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Ofast")
endif()

target_include_directories(gmtk2025 PRIVATE "./")

#set(LINK_OPTIONS "${CMAKE_C_FLAGS} -sEXPORTED_RUNTIME_METHODS=[ccall,UTF8ToString,stringToUTF8,lengthBytesUTF8]" "--shell-file ./shell_minimal.html")

if(EMSCRIPTEN)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -sUSE_SDL=3 -O3")
    #set(LINK_OPTIONS "${LINK_OPTIONS} -sEXPORTED_RUNTIME_METHODS=[ccall,UTF8ToString,stringToUTF8,lengthBytesUTF8] --shell-file ./shell_minimal.html")
    
    #set(EMMAKEN_CFLAGS "")
    set (CMAKE_EXECUTABLE_SUFFIX ".html")
    message("using emscripten")
else()
    find_package(SDL3 REQUIRED)
    target_link_libraries(gmtk2025 PUBLIC SDL3::SDL3)    
    message("not using emscripten")
endif()

