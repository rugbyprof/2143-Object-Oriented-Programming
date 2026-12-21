cmake_minimum_required(VERSION 3.20)
project(PartyBattle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# ------------------------------------------------------------------
# FTXUI draws the --animate / --play arena view. It's downloaded and
# built automatically the first time you configure (needs internet once).
# ------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(ftxui
  URL https://github.com/ArthurSonzogni/FTXUI/archive/refs/tags/v6.1.9.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(FTXUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(FTXUI_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(ftxui)

# Every .cpp in src/ is compiled automatically.
# (Added a new .cpp file? Re-run the configure step: cmake -S . -B build)
file(GLOB BATTLE_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(battle ${BATTLE_SOURCES})

target_link_libraries(battle PRIVATE ftxui::dom ftxui::screen)
target_compile_options(battle PRIVATE -Wall -Wextra -pedantic)

if(MINGW)
  target_link_options(battle PRIVATE -static)
endif()
