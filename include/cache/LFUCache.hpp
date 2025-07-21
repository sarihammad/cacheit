#pragma once
/**
 * @file LFUCache.hpp
 * @brief Defines an LFU (Least Frequently Used) cache implementation.
 */

#include "cache/Cache.hpp"
#include "cache/CacheEntry.hpp"
#include <unordered_map>
#include <list>
#include <memory>
#include <mutex>

namespace cacheit {

/**
 * @class LFUCache
 * @brief A fixed-capacity cache that evicts the least frequently used items.
 *        If multiple items share the same frequency, the least recently used among them is evicted.
 */
class LFUCache : public Cache {
public:
    /**
     * @brief Constructs an LFUCache with a fixed capacity.
     * @param capacity Maximum number of items in the cache.
     */
    explicit LFUCache(size_t capacity);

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
        int frequency;
        ListIterator position;
    };

    void promote(const std::string& key);

    size_t max_capacity_;
    int min_freq_;
    std::unordered_map<std::string, CacheNode> cache_map_;         // key → node
    std::unordered_map<int, std::list<std::string>> freq_buckets_; // freq → list of keys
    mutable std::mutex mutex_;

};

} // namespace cacheit