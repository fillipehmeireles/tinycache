#include "tinycache.hpp"
#include <gtest/gtest.h>
#include <optional>

TEST(TinyCacheTest, SetCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  tc.set("second_cache", "32");
  auto cache = tc.get("second_cache");
  EXPECT_TRUE(cache.has_value());
  TinyCache::Entry v = cache.value();
  EXPECT_EQ(v.value, "32");
}

TEST(TinyCacheTest, UpdateCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  tc.set("first_cache", "32");
  auto cache = tc.get("first_cache");
  EXPECT_TRUE(cache.has_value());
  TinyCache::Entry v = cache.value();
  EXPECT_EQ(v.value, "32");
}

TEST(TinyCacheTest, GetCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  auto cache = tc.get("first_cache");
  EXPECT_TRUE(cache.has_value());
  TinyCache::Entry v = cache.value();
  EXPECT_EQ(v.value, "23");
}

TEST(TinyCacheTest, DelCacheTestSuccess) {
  TinyCache tc(1);
  tc.set("first_cache", "23");
  tc.del("first_cache");
  auto cache = tc.get("first_cache");
  EXPECT_FALSE(cache.has_value());
}
