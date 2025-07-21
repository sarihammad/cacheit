#include <gtest/gtest.h>
#include "cache/LRUCache.hpp"
#include "utils/CacheSweeper.hpp"
#include <thread>
#include <chrono>

using namespace cacheit;

class TTLTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache = std::make_shared<LRUCache>(5);
    }

    std::shared_ptr<Cache> cache;
};

TEST_F(TTLTest, EntryShouldExpireAfterTTL) {
    cache->put("key", "value", 2);  // TTL = 2 seconds
    std::this_thread::sleep_for(std::chrono::seconds(3));  // Wait past TTL
    EXPECT_EQ(cache->get("key"), std::nullopt);  // Should be expired
}

TEST_F(TTLTest, EntryShouldBePresentBeforeTTLExpires) {
    cache->put("key", "value", 3);  // TTL = 3 seconds
    std::this_thread::sleep_for(std::chrono::seconds(1));  // Not expired yet
    EXPECT_EQ(cache->get("key"), "value");
}

TEST_F(TTLTest, CacheSweeperShouldCleanExpiredKeys) {
    cache->put("ephemeral", "temp", 1);  // Expires in 1s
    cache->put("persistent", "data", 10);  // Long TTL

    // Start cache sweeper thread to clean every 2s
    CacheSweeper sweeper(cache, std::chrono::seconds(2));
    std::this_thread::sleep_for(std::chrono::seconds(3));

    EXPECT_EQ(cache->get("ephemeral"), std::nullopt);     // Expired and swept
    EXPECT_EQ(cache->get("persistent"), "data");          // Still present
}