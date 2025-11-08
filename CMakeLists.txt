cmake_minimum_required(VERSION 3.10)

project(10xcards_anbernic)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Ręczne wskazanie ścieżek do konfiguracji SDL2 dla cross-kompilacji w Ubuntu
# To jest potrzebne, ponieważ domyślne wyszukiwanie CMake czasem zawodzi w WSL.
if(CMAKE_TOOLCHAIN_FILE AND EXISTS "${CMAKE_TOOLCHAIN_FILE}")
    set(SDL2_DIR "/usr/lib/arm-linux-gnueabihf/cmake/SDL2")
    # set(SDL2_ttf_DIR "/usr/lib/arm-linux-gnueabihf/cmake/SDL2ttf") # Usunięte, ponieważ plik nie istnieje
endif()

# Znajdź pakiet SDL2.
find_package(SDL2 REQUIRED)
# Nie szukamy już SDL2_ttf przez find_package, bo brakuje plików konfiguracyjnych.

# Dodaj ścieżki do nagłówków znalezione przez find_package
include_directories(${SDL2_INCLUDE_DIRS})

add_executable(10xcards_anbernic src/main.cpp src/Card.cpp src/Deck.cpp src/Game.cpp)

# Połącz (linkuj) biblioteki
target_link_libraries(10xcards_anbernic 
    PRIVATE ${SDL2_LIBRARIES} -lSDL2_ttf
)

# Kopiuj katalog data do katalogu z plikiem wykonywalnym
add_custom_command(TARGET 10xcards_anbernic POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data
    $<TARGET_FILE_DIR:10xcards_anbernic>/data
    COMMENT "Copying data files to build directory"
)
