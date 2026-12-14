cmake_minimum_required(VERSION 3.20)
project(MXLex VERSION 0.1.0 LANGUAGES CXX)

if(WIN32 AND CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "C:/acmx/lsc" CACHE PATH "Install path prefix" FORCE)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(mxlex STATIC
    source/token.cpp
    source/scanner.cpp
)

add_library(MXLex::mxlex ALIAS mxlex)

target_include_directories(mxlex PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

add_executable(test-lex main.cpp)
if(MINGW)
    target_link_options(test-lex PRIVATE -municode)
endif()

foreach(target IN ITEMS mxlex test-lex)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -pedantic)
    endif()
endforeach()

target_compile_features(mxlex PUBLIC cxx_std_23)

target_link_libraries(test-lex PRIVATE mxlex)

include(CTest)
if(BUILD_TESTING)
    add_executable(scanner-tests tests/scanner.cpp)
    target_link_libraries(scanner-tests PRIVATE mxlex)
    add_test(NAME scanner-regressions COMMAND scanner-tests)
    set(scanner_input "${CMAKE_CURRENT_BINARY_DIR}/lexer 雪.c")
    file(WRITE "${scanner_input}" "int value = 42;\r\n")
    add_test(NAME scanner-cli COMMAND test-lex "${scanner_input}")
    set_tests_properties(scanner-cli PROPERTIES PASS_REGULAR_EXPRESSION "42")
endif()

install(TARGETS mxlex
    EXPORT MXLexTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY MXLex/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/MXLex
    FILES_MATCHING PATTERN "*.hpp"
)

install(EXPORT MXLexTargets
    FILE MXLexTargets.cmake
    NAMESPACE MXLex::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MXLex
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/MXLexConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/MXLexConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MXLex
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/MXLexConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/MXLexConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/MXLexConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MXLex
)
