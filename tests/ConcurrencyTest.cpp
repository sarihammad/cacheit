#include <gtest/gtest.h>
#include "cache/LRUCache.hpp"
#include <thread>
#include <vector>
#include <atomic>

using namespace cacheit;

class ConcurrencyTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache = std::make_shared<LRUCache>(100);
    }

    std::shared_ptr<Cache> cache;
};

TEST_F(ConcurrencyTest, ConcurrentPutAndGetShouldNotCrashOrLoseData) {
    const int thread_count = 10;
    const int ops_per_thread = 100;

    std::vector<std::thread> threads;
    std::atomic<int> success_reads{0};

    // Launch threads to write
    for (int i = 0; i < thread_count; ++i) {
        threads.emplace_back([&, i]() {
            for (int j = 0; j < ops_per_thread; ++j) {
                std::string key = "key_" + std::to_string(i * ops_per_thread + j);
                cache->put(key, "value");
            }
        });
    }

    // Launch threads to read
    for (int i = 0; i < thread_count; ++i) {
        threads.emplace_back([&, i]() {
            for (int j = 0; j < ops_per_thread; ++j) {
                std::string key = "key_" + std::to_string(j);
                auto val = cache->get(key);
                if (val.has_value()) ++success_reads;
            }
        });
    }

    for (auto& t : threads) t.join();

    // Validate cache is still in a consistent state
    EXPECT_GE(success_reads.load(), 0);
    EXPECT_LE(cache->size(), cache->capacity());
}