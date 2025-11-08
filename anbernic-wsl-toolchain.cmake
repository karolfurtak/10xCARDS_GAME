# Określenie systemu docelowego
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Określenie kompilatora krzyżowego
set(CMAKE_C_COMPILER arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)

# Dodatkowa ścieżka do nagłówków SDL2_ttf, które nie są poprawnie wykrywane
include_directories(/usr/include/SDL2)

# Określenie ścieżki do głównego katalogu systemu docelowego (sysroot)
# To jest kluczowe, aby CMake mógł znaleźć biblioteki i nagłówki ARM
set(CMAKE_FIND_ROOT_PATH /usr/arm-linux-gnueabihf)

# Ustawienie trybu wyszukiwania, aby CMake szukał tylko w sysroot
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
