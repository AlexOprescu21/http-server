cmake_minimum_required(VERSION 3.16)
project(http_server LANGUAGES CXX)

# Folosim C++17 și avertismente stricte
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Căutăm librăriile pentru thread-uri și SQLite3
find_package(Threads REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(nlohmann_json REQUIRED)

# Executabilul principal (vom adăuga aici fișierele .cpp pe măsură ce avansăm)
add_executable(server
    src/main.cpp
    src/Http.cpp
    src/Router.cpp
)

# Unde caută compilatorul fișierele .hpp
target_include_directories(server PRIVATE include)

# Flag-uri de compilare (te ajută să prinzi bug-uri din timp)
target_compile_options(server PRIVATE -Wall -Wextra -Wpedantic)

# Link-uim pthread și sqlite3
target_link_libraries(server PRIVATE
    Threads::Threads
    SQLite::SQLite3
    nlohmann_json::nlohmann_json
)