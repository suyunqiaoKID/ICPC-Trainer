cmake_minimum_required(VERSION 3.10)
project(ICPCTrainer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

file(GLOB SOURCES "src/*.cpp")

add_executable(ICPCTrainer ${SOURCES})

find_package(nlohmann_json QUIET)
if (nlohmann_json_FOUND)
    target_link_libraries(ICPCTrainer PRIVATE nlohmann_json::nlohmann_json)
endif()

find_package(OpenSSL REQUIRED)
target_link_libraries(ICPCTrainer PRIVATE OpenSSL::SSL OpenSSL::Crypto)
target_compile_definitions(ICPCTrainer PRIVATE CPPHTTPLIB_OPENSSL_SUPPORT)