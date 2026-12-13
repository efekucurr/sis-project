cmake_minimum_required(VERSION 3.16)
project(sis_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

add_library(sis_core STATIC
    src/db.cpp
    src/logger.cpp
    src/validation.cpp
    src/student_repository.cpp)
target_include_directories(sis_core PUBLIC include ${PQXX_INCLUDE_DIRS})
target_link_directories(sis_core PUBLIC ${PQXX_LIBRARY_DIRS})
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARIES})
target_compile_options(sis_core PUBLIC -Wall -Wextra)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
install(TARGETS sis RUNTIME DESTINATION bin)

option(BUILD_TESTS "Build the tests" ON)
if(BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/tests")
    enable_testing()
    add_executable(unit_tests tests/test_validation.cpp)
    target_link_libraries(unit_tests PRIVATE sis_core)
    add_test(NAME unit_tests COMMAND unit_tests)
    add_executable(integration_tests tests/test_repository.cpp)
    target_link_libraries(integration_tests PRIVATE sis_core)
    add_test(NAME integration_tests COMMAND integration_tests)
endif()
