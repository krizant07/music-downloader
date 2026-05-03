cmake_minimum_required(VERSION 3.5)
project(music-downloader)

set( CMAKE_EXPORT_COMPILE_COMMANDS ON )

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(MUSICBRAINZ REQUIRED libmusicbrainz5)
pkg_check_modules(NOTCURSES REQUIRED notcurses)
pkg_check_modules(NOTCURSES-CORE REQUIRED notcurses-core)


set( SOURCES
    src/main.cpp
    src/utils.cpp
)

add_executable( music-downloader ${SOURCES} )

target_include_directories( music-downloader PRIVATE
    include
    ${MUSICBRAINZ_INCLUDE_DIRS}
    ${NOTCURSES_INCLUDE_DIRS}
    ${NOTCURSES-CORE_INCLUDE_DIRS}
)

target_link_libraries( music-downloader PRIVATE
    ${MUSICBRAINZ_LIBRARIES}
    ${NOTCURSES_LIBRARIES}
    ${NOTCURSES-CORE_LIBRARIES}
)
