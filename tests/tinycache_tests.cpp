#include "tinycache.hpp"
#include <gtest/gtest.h>

TEST(TinyCacheTest, SetCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  tc.set("second_cache", "32");
  // TODO assert
}


TEST(TinyCacheTest, UpdateCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  tc.set("first_cache", "32");

  // TODO assert
}

TEST(TinyCacheTest, GetCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  auto cache = tc.get("first_cache");
  if(cache.has_value())
  {
    // TODO assert
  }
}
