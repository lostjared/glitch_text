cmake_minimum_required(VERSION 3.13)
project(glitch_test VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(twist-app twist-app.cpp)
add_executable(scramble scramble.cpp)
add_executable(rev-text rev.cpp)
add_executable(switch-case switch_case.cpp)
add_executable(to-hex tohex.cpp)
add_executable(output-text output-text.cpp)
add_executable(unhex-text unhex.cpp)
add_executable(skip-space skip.cpp)
add_executable(shuffle-text shuffle.cpp)
add_executable(minify-text minify.cpp)
include(GNUInstallDirs)
install(TARGETS twist-app scramble rev-text switch-case to-hex output-text unhex-text skip-space shuffle-text minify-text
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

configure_file(cmake/uninstall.cmake.in cmake_uninstall.cmake @ONLY)
add_custom_target(uninstall
    COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
    VERBATIM
)
