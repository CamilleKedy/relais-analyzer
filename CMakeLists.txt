cmake_minimum_required(VERSION 3.16)

project(relais-analyzer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SQL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/db/schema.sql")

file(GLOB_RECURSE PYTHON_SCRIPTS
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/*.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/src/*.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/tests/*.py"
)

add_executable(relais-analyzer
    main.cpp
)

add_custom_target(PythonScripts SOURCES ${PYTHON_SCRIPTS})
add_custom_target(DatabaseSchema SOURCES ${SQL_FILES})

add_custom_command(
    TARGET relais-analyzer
    COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_CURRENT_SOURCE_DIR}/db/schema.sql
            ${CMAKE_CURRENT_BINARY_DIR}/db/schema.sql
    COMMENT "Copying database schema to build directory..."
)

include(GNUInstallDirs)
install(TARGETS relais-analyzer
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
