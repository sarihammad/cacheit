#pragma once
/**
 * @file LRUCache.hpp
 * @brief Defines an LRU (Least Recently Used) thread-safe cache implementation.
 */

#include "cache/Cache.hpp"
#include "cache/CacheEntry.hpp"
#include <unordered_map>
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <string>

namespace cacheit {

/**
 * @class LRUCache
 * @brief A thread-safe, fixed-capacity LRU cache that evicts the least recently used item.
 */
class LRUCache : public Cache {
public:
    explicit LRUCache(size_t capacity);

    void put(const std::string& key,
             const std::string& value,
             std::optional<int> ttl_seconds = std::nullopt) override;

    std::optional<std::string> get(const std::string& key) override;

    bool remove(const std::string& key) override;

    [[nodiscard]] std::unordered_map<std::string, std::pair<std::string, std::optional<int>>> snapshot() const override;

    void clear() override;

    [[nodiscard]] size_t size() const noexcept override;

    [[nodiscard]] size_t capacity() const noexcept override;

private:
    using ListIterator = std::list<std::string>::iterator;

    struct CacheNode {
        std::unique_ptr<CacheEntry> entry;
        ListIterator lru_position;
    };

    size_t max_capacity_;
    std::list<std::string> lru_list_; // Front = most recently used
    std::unordered_map<std::string, CacheNode> cache_map_;
    mutable std::mutex mutex_; // Ensures thread safety
};

}
