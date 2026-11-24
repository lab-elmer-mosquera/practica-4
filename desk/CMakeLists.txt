cmake_minimum_required(VERSION 4.3)

project(practica-4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(practica-4 main.cpp
)

target_compile_definitions(practica-4 PRIVATE
    RUTA_INOUT="${CMAKE_SOURCE_DIR}/inout/"
)

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/inout")

include(GNUInstallDirs)
install(TARGETS practica-4
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
