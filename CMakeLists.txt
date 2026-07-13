cmake_minimum_required(VERSION 3.10)
project(MonMoteur)

# Configuration C++
set(CMAKE_CXX_STANDARD 17)

# Trouver les bibliothèques (assurez-vous d'avoir GLFW et GLAD installés)
find_package(glfw3 REQUIRED)
find_package(Threads REQUIRED)

# Liste de vos fichiers sources
add_executable(MonMoteur src/main.cpp)

# Lier les bibliothèques
target_link_libraries(MonMoteur PRIVATE glfw Threads::Threads)