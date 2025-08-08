cmake_minimum_required(VERSION 3.16)
project(Snake)

set(CMAKE_CXX_STANDARD 17)

# Dodaj SDL2 z external
add_subdirectory(external)

# Pobierz ścieżki include SDL2
get_target_property(SDL2_INCLUDE_DIRS SDL2::SDL2 INTERFACE_INCLUDE_DIRECTORIES)

# Znajdź źródła
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)

# Tworzenie Snake.exe
add_executable(Snake ${SOURCES})

# Dodaj include do src i SDL2
target_include_directories(Snake PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${SDL2_INCLUDE_DIRS}
)

# Powiąż z SDL2 (BEZ SDL2main)
target_link_libraries(Snake SDL2::SDL2)

# Wyłącz redefinicję main
target_compile_definitions(Snake PRIVATE SDL_MAIN_HANDLED)

# Ścieżki do DLL
set(DIST_DIR "${CMAKE_SOURCE_DIR}/dist")
set(SDL2_DIR "${CMAKE_BINARY_DIR}/_deps/sdl2-build")

# Tworzenie run_snake.bat – ustawia PATH dla DLL i uruchamia Snake.exe
add_custom_command(TARGET Snake POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "set PATH=${DIST_DIR};${SDL2_DIR};%PATH%" > ${CMAKE_BINARY_DIR}/run_snake.bat
    COMMAND ${CMAKE_COMMAND} -E echo "Snake.exe" >> ${CMAKE_BINARY_DIR}/run_snake.bat
    COMMENT "Tworzenie run_snake.bat z PATH do dist i SDL2.dll"
)
