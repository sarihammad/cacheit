option(BUILD_BENCHMARKS "Build benchmarks" ON)

cmake_minimum_required(VERSION 3.16)
project(cacheit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BENCHMARK_ENABLE_TESTING OFF)
set(BENCHMARK_USE_BUNDLED_GTEST OFF)

add_subdirectory(extern/benchmark)

include(FetchContent)
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.2
)
FetchContent_MakeAvailable(json)

file(GLOB_RECURSE CACHEIT_SOURCES CONFIGURE_DEPENDS
     src/cache/*.cpp
     src/persistence/*.cpp
     src/utils/*.cpp)

add_library(cacheit_lib ${CACHEIT_SOURCES})
target_include_directories(cacheit_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(cacheit_lib PUBLIC nlohmann_json::nlohmann_json)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests
    tests/CacheTest.cpp
    tests/TTLTest.cpp
    tests/ConcurrencyTest.cpp
    tests/PersistenceTest.cpp
)
target_link_libraries(tests PRIVATE gtest_main cacheit_lib)
add_test(NAME AllTests COMMAND tests)
add_test(NAME Benchmarks COMMAND benchmarks)

if(BUILD_BENCHMARKS)
    enable_testing()
    add_executable(benchmarks benchmarks/CacheBenchmark.cpp)
    target_link_libraries(benchmarks PRIVATE benchmark::benchmark_main cacheit_lib)
    add_executable(cacheit src/main.cpp)
    target_link_libraries(cacheit PRIVATE cacheit_lib)
endif()

install(TARGETS cacheit_lib
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        RUNTIME DESTINATION bin)
install(DIRECTORY src/ DESTINATION include FILES_MATCHING PATTERN "*.hpp")