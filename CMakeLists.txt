cmake_minimum_required(VERSION 4.3.0)
project(DSA LANGUAGES CXX)

add_library(dsa INTERFACE)
target_include_directories(dsa INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(dsa INTERFACE cxx_std_14)

include(CTest)

if(BUILD_TESTING)
  file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp"
  )

  if(TEST_SOURCES)
    include(FetchContent)
    FetchContent_Declare(
      Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2.git
      GIT_TAG v3.16.1
      GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(Catch2)

    list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
    include(Catch)

    add_executable(dsa_tests ${TEST_SOURCES})
    target_link_libraries(dsa_tests PRIVATE dsa Catch2::Catch2WithMain)
    catch_discover_tests(dsa_tests)
  endif()
endif()

