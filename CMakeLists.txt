cmake_minimum_required(VERSION 3.10)
project(ServerTests)

set(CMAKE_CXX_STANDARD 11)

find_package(PkgConfig REQUIRED)
pkg_check_modules(UNITTESTPP REQUIRED UnitTest++)

# Основной сервер
add_executable(server 
    ../main.cpp
    ../server.cpp
    ../config.cpp
    ../logger.cpp
    ../authenticator.cpp
    ../network.cpp
)

add_executable(server_tests
    ../test_config.cpp
    ../test_logger.cpp
    ../test_authenticator.cpp
    ../test_server.cpp
    ../test_network.cpp
    ../main_test.cpp
    # ДОБАВЛЯЕМ ИСХОДНЫЕ ФАЙЛЫ МОДУЛЕЙ
    ../config.cpp
    ../logger.cpp
    ../authenticator.cpp
    ../network.cpp
    ../server.cpp
)

target_include_directories(server_tests PRIVATE ${UNITTESTPP_INCLUDE_DIRS})
target_link_libraries(server_tests ${UNITTESTPP_LIBRARIES})

find_library(CRYPTOPP_LIBRARY cryptopp)
target_link_libraries(server ${CRYPTOPP_LIBRARY} pthread)
target_link_libraries(server_tests ${CRYPTOPP_LIBRARY} pthread)

message(STATUS "Building with UnitTest++")
message(STATUS "UnitTest++ include: ${UNITTESTPP_INCLUDE_DIRS}")
message(STATUS "UnitTest++ libraries: ${UNITTESTPP_LIBRARIES}")