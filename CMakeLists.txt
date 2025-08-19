cmake_minimum_required(VERSION 3.16)
project(PasswordManagerPro VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(PMP_BUILD_TESTS "Build unit tests" ON)

# Enable folders in IDEs
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Find OpenSSL (for cryptography)
find_package(OpenSSL REQUIRED)

message(STATUS "Using bundled minimal JSON parser (limited). Replace include/nlohmann/json.hpp with full library for production.")

add_library(pmp_lib
    src/crypto.cpp
    src/storage.cpp
    src/cli.cpp
)

target_include_directories(pmp_lib
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

if (MSVC)
    target_compile_options(pmp_lib PRIVATE /W4 /permissive-)
else()
    target_compile_options(pmp_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(pmp_lib PUBLIC OpenSSL::Crypto)

# Filesystem linking (older libstdc++ versions)
include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_LIBRARIES stdc++fs)
set(CODE "#include <filesystem>\nint main(){ std::filesystem::path p=std::filesystem::current_path(); (void)p; return 0; }")
check_cxx_source_compiles("${CODE}" HAS_FILESYSTEM)
if (NOT HAS_FILESYSTEM)
    target_link_libraries(pmp_lib PUBLIC stdc++fs)
endif()

add_executable(pmp src/main.cpp)

target_link_libraries(pmp PRIVATE pmp_lib)

if (PMP_BUILD_TESTS)
    enable_testing()
    add_executable(test_crypto tests/test_crypto.cpp)
    target_link_libraries(test_crypto PRIVATE pmp_lib)
    add_test(NAME test_crypto COMMAND test_crypto)

    add_executable(test_storage tests/test_storage.cpp)
    target_link_libraries(test_storage PRIVATE pmp_lib)
    add_test(NAME test_storage COMMAND test_storage)
endif()

install(TARGETS pmp RUNTIME DESTINATION bin)
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/ DESTINATION include)
