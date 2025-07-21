#include "cache/LRUCache.hpp"
#include "utils/Logger.hpp"
#include <utility>
#include <thread>

namespace cacheit {

LRUCache::LRUCache(size_t capacity) : max_capacity_(capacity) {}

void LRUCache::put(const std::string& key, const std::string& value, std::optional<int> ttl_seconds) {
    std::scoped_lock lock(mutex_);
    // If already exists, update value and move to front
    auto it = cache_map_.find(key);
    if (it != cache_map_.end()) {
        it->second.entry = std::make_unique<CacheEntry>(value, ttl_seconds);
        lru_list_.erase(it->second.lru_position);
        lru_list_.push_front(key);
        it->second.lru_position = lru_list_.begin();
        Logger::log(LogLevel::INFO, "Inserted key: " + key);
        return;
    }

    // insert new entry
    if (cache_map_.size() >= max_capacity_) {
        // evict least recently used from the back
        const auto& lru_key = lru_list_.back();
        Logger::log(LogLevel::WARN, "Evicted key due to LRU: " + lru_key);
        cache_map_.erase(lru_key);
        lru_list_.pop_back();
    }

    lru_list_.push_front(key);
    cache_map_[key] = CacheNode {
        std::make_unique<CacheEntry>(value, ttl_seconds),
        lru_list_.begin()
    };
    Logger::log(LogLevel::INFO, "Inserted key: " + key);
}

std::optional<std::string> LRUCache::get(const std::string& key) {
    auto it = cache_map_.find(key);
    if (it == cache_map_.end()) return std::nullopt;

    auto& entry = it->second.entry;
    if (entry->isExpired()) {
        Logger::log(LogLevel::INFO, "Expired key on access: " + key);
        remove(key);
        return std::nullopt;
    }

    entry->incrementAccessCount(); // For potential future LFU hybrid

    // move to most recently used at the front
    lru_list_.erase(it->second.lru_position);
    lru_list_.push_front(key);
    it->second.lru_position = lru_list_.begin();

    return entry->getValue();
}

bool LRUCache::remove(const std::string& key) {
    std::scoped_lock lock(mutex_);

    auto it = cache_map_.find(key);
    if (it == cache_map_.end()) return false;

    lru_list_.erase(it->second.lru_position);
    cache_map_.erase(it);
    Logger::log(LogLevel::INFO, "Removed key: " + key);
    return true;
}

std::unordered_map<std::string, std::pair<std::string, std::optional<int>>> LRUCache::snapshot() const {
    std::scoped_lock lock(mutex_);
    std::unordered_map<std::string, std::pair<std::string, std::optional<int>>> snapshot;

    for (const auto& [key, node] : cache_map_) {
        snapshot[key] = {
            node.entry->getValue(),
            node.entry->getTTL()
        };
    }

    return snapshot;
}

void LRUCache::clear() {
    std::scoped_lock lock(mutex_);
    cache_map_.clear();
    lru_list_.clear();
}

size_t LRUCache::size() const noexcept {
    std::scoped_lock lock(mutex_);
    return cache_map_.size();
}

size_t LRUCache::capacity() const noexcept {
    return max_capacity_;
}

}