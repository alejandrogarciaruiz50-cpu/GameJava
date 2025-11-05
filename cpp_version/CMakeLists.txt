cmake_minimum_required(VERSION 3.10)
project(BattleSceneGame VERSION 1.0)

# Configurar C++ moderno
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontrar SFML
find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

# Incluir directorios
include_directories(${CMAKE_SOURCE_DIR}/include)

# Agregar subdirectorios
add_subdirectory(src)

# Copiar recursos al directorio de compilación
file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_BINARY_DIR})