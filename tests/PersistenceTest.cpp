#include <gtest/gtest.h>
#include "cache/LRUCache.hpp"
#include "persistence/PersistenceManager.hpp"
#include <fstream>
#include <cstdio>  // for std::remove

using namespace cacheit;

class PersistenceTest : public ::testing::Test {
protected:
    void SetUp() override {
        cache = std::make_shared<LRUCache>(10);
        manager = createPersistenceManager();
        temp_file = "temp_cache_dump.json";
    }

    void TearDown() override {
        std::remove(temp_file.c_str());  // Clean up after test
    }

    std::shared_ptr<Cache> cache;
    std::unique_ptr<PersistenceManager> manager;
    std::string temp_file;
};

TEST_F(PersistenceTest, SaveAndLoadCacheEntries) {
    // insert initial data
    cache->put("user:1", "Alice", 60);
    cache->put("user:2", "Bob", 120);

    // save to file
    manager->save(cache, temp_file);

    // clear cache
    cache->clear();
    EXPECT_EQ(cache->size(), 0);

    // load from file
    manager->load(cache, temp_file);

    // validate restored content
    EXPECT_EQ(cache->get("user:1"), "Alice");
    EXPECT_EQ(cache->get("user:2"), "Bob");
    EXPECT_EQ(cache->size(), 2);
}