#include <gtest/gtest.h>
#include "cache/LRUCache.hpp"

using namespace cacheit;

class CacheTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache = std::make_shared<LRUCache>(3);
    }

    std::shared_ptr<Cache> cache;
};

TEST_F(CacheTest, PutAndGetShouldReturnCorrectValue) {
    cache->put("key1", "value1");
    cache->put("key2", "value2");

    EXPECT_EQ(cache->get("key1"), "value1");
    EXPECT_EQ(cache->get("key2"), "value2");
}

TEST_F(CacheTest, OverwritingKeyShouldUpdateValue) {
    cache->put("key1", "initial");
    cache->put("key1", "updated");

    EXPECT_EQ(cache->get("key1"), "updated");
}

TEST_F(CacheTest, RemoveShouldDeleteKey) {
    cache->put("key1", "value1");
    EXPECT_TRUE(cache->remove("key1"));
    EXPECT_EQ(cache->get("key1"), std::nullopt);
    EXPECT_FALSE(cache->remove("key1"));  // Already removed
}

TEST_F(CacheTest, EvictionShouldRemoveLeastRecentlyUsed) {
    cache->put("a", "1");
    cache->put("b", "2");
    cache->put("c", "3");

    // Access 'a' to make it recently used
    cache->get("a");

    // Insert 4th item, should evict 'b'
    cache->put("d", "4");

    EXPECT_NE(cache->get("a"), std::nullopt); // Should still exist
    EXPECT_EQ(cache->get("b"), std::nullopt); // Should be evicted
    EXPECT_EQ(cache->get("c"), "3");
    EXPECT_EQ(cache->get("d"), "4");
}