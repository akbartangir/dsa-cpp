#include <catch2/catch_test_macros.hpp>
#include <utility>

#include "ds/Vector.hpp"

// first test case
TEST_CASE("default construction an empty vector", "[Vector]") {
  Vector<int> vec;

  CHECK(vec.size() == 0);
  CHECK(vec.empty());
}

// Test case from Catch2 documentation
TEST_CASE("vectors can be sized and resized", "[Vector]") {
  Vector<int> vec(5);

  CHECK(vec.size() == 5);
  CHECK(vec.capacity() >= 5);

  SECTION("resizing bigger changes size and capacity") {
    vec.resize(10);

    CHECK(vec.size() == 10);
    CHECK(vec.capacity() >= 10);
  }
  SECTION("resizing smaller changes size but not capacity") {
    vec.resize(0);

    CHECK(vec.size() == 0);
    CHECK(vec.capacity() >= 5);
  }
  SECTION("reserving bigger changes capacity but not size") {
    vec.reserve(10);

    CHECK(vec.size() == 5);
    CHECK(vec.capacity() >= 10);
  }
  SECTION("reserving smaller does not change capacity or size") {
    vec.reserve(0);

    CHECK(vec.size() == 5);
    CHECK(vec.capacity() >= 5);
  }
}

// To be continued
