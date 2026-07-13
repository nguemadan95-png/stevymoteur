cmake_minimum_required(VERSION 3.16)
project(MonMoteur LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Dépendances externes ---
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

# GLAD (chargeur d'extensions OpenGL) : à générer soi-même, voir README.md
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# --- Exécutable principal ---
add_executable(MonMoteur
    src/main.cpp
)

target_include_directories(MonMoteur PRIVATE src)

target_link_libraries(MonMoteur PRIVATE
    glad
    glfw
    OpenGL::GL
    glm::glm
)

if(MSVC)
    target_compile_options(MonMoteur PRIVATE /W4)
else()
    target_compile_options(MonMoteur PRIVATE -Wall -Wextra)
endif()

# Copie le dossier shaders/ à côté de l'exécutable après chaque build
add_custom_command(TARGET MonMoteur POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders
    $<TARGET_FILE_DIR:MonMoteur>/shaders
)
