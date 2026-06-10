cmake_minimum_required(VERSION 3.16)

project(relais-analyzer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SQL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/db/schema.sql")

file(GLOB_RECURSE PYTHON_SCRIPTS
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/*.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/src/*.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/tests/*.py"
)

include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)
enable_testing()

add_executable(relais-analyzer
    main.cpp
    cpp/include/databasemanager.h cpp/src/databasemanager.cpp
    cpp/include/sqlite3.h cpp/src/sqlite3.c
)

target_include_directories(relais-analyzer
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/cpp/include
)


add_executable(relais-analyzer-test
    cpp/tests/databasemanager_test.cpp
    cpp/src/databasemanager.cpp
    cpp/src/sqlite3.c
)
target_include_directories(relais-analyzer-test
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/cpp/include
)
target_link_libraries(relais-analyzer-test PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(relais-analyzer-test)

add_custom_command(
    TARGET relais-analyzer
    COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_CURRENT_SOURCE_DIR}/db/schema.sql
            ${CMAKE_CURRENT_BINARY_DIR}/db/schema.sql
    COMMENT "Copying database schema to build directory..."
)

add_custom_command(
    TARGET relais-analyzer-test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/db
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/db/test_antennas.db
            ${CMAKE_CURRENT_BINARY_DIR}/db/test_antennas.db
    COMMENT "Copying test database to build directory..."
)

add_custom_target(PythonScripts SOURCES ${PYTHON_SCRIPTS})
add_custom_target(DatabaseSchema SOURCES ${SQL_FILES})

include(GNUInstallDirs)
install(TARGETS relais-analyzer
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
