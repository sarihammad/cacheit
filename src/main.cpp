/**
 * @file main.cpp
 * @brief Entry point to test CacheIt system with config and TTL support.
 */

#include "cache/EvictionFactory.hpp"
#include "persistence/PersistenceManager.hpp"
#include "utils/CacheSweeper.hpp"
#include "utils/Logger.hpp"
#include "utils/TimeUtils.hpp"

#include <fstream>
#include <nlohmann/json.hpp>
#include <thread>
#include <chrono>
#include <iostream>

using json = nlohmann::json;
using namespace cacheit;

int main() {
    try {
        // load config
        std::ifstream configFile("config.json");
        if (!configFile) throw std::runtime_error("Missing config.json file");

        json config;
        configFile >> config;

        // set log level
        std::string logLevel = config.value("log_level", "INFO");
        if (logLevel == "INFO") Logger::setLogLevel(LogLevel::INFO);
        else if (logLevel == "WARN") Logger::setLogLevel(LogLevel::WARN);
        else if (logLevel == "ERROR") Logger::setLogLevel(LogLevel::ERROR);

        // eviction policy
        std::string policyStr = config.value("eviction_policy", "LRU");
        EvictionType policy = (policyStr == "LFU") ? EvictionType::LFU : EvictionType::LRU;
        size_t capacity = config.value("capacity", 100);
        auto cache = EvictionFactory::create(policy, capacity)->getCache();

        // TTL and persistence settings
        int default_ttl = config.value("default_ttl", 10);
        std::string persistence_file = config.value("persistence_file", "cache_dump.json");
        int sweep_interval = config.value("sweep_interval_seconds", 5);

        // load persisted data if available
        auto persistence = createPersistenceManager();
        try {
            persistence->load(cache, persistence_file);
            Logger::log(LogLevel::INFO, "Cache loaded from disk.");
        } catch (...) {
            Logger::log(LogLevel::WARN, "No previous cache state found or load failed.");
        }

        // start TTL cleanup thread
        CacheSweeper sweeper(cache, std::chrono::seconds(sweep_interval));

        // simulated interactions
        Logger::log(LogLevel::INFO, "Putting keys...");
        cache->put("user:1", "Alice", default_ttl);
        cache->put("user:2", "Bob", default_ttl + 5);
        cache->put("session:abc", "token123", default_ttl);

        std::this_thread::sleep_for(std::chrono::seconds(2));
        Logger::log(LogLevel::INFO, "Get user:1 -> " + cache->get("user:1").value_or("null"));

        std::this_thread::sleep_for(std::chrono::seconds(10));
        Logger::log(LogLevel::INFO, "Get user:1 after TTL -> " + cache->get("user:1").value_or("expired"));

        cache->remove("user:2");

        // save on exit
        Logger::log(LogLevel::INFO, "Saving cache to disk...");
        persistence->save(cache, persistence_file);
        Logger::log(LogLevel::INFO, "Shutdown complete.");

    } catch (const std::exception& ex) {
        Logger::log(LogLevel::ERROR, std::string("Fatal error: ") + ex.what());
        return 1;
    }

    return 0;
}