#include "cache/LFUCache.hpp"

namespace cacheit {

LFUCache::LFUCache(size_t capacity) : max_capacity_(capacity), min_freq_(0) {}

void LFUCache::put(const std::string& key,
                   const std::string& value,
                   std::optional<int> ttl_seconds) {
                
    std::scoped_lock lock(mutex_);

    if (max_capacity_ == 0) return;

    auto it = cache_map_.find(key);

    if (it != cache_map_.end()) {
        // Update existing value
        it->second.entry = std::make_unique<CacheEntry>(value, ttl_seconds);
        promote(key);
        return;
    }

    // Evict if necessary
    if (cache_map_.size() >= max_capacity_) {
        auto& lfu_list = freq_buckets_[min_freq_];
        const std::string& evict_key = lfu_list.back();
        lfu_list.pop_back();
        cache_map_.erase(evict_key);
        if (lfu_list.empty()) freq_buckets_.erase(min_freq_);
    }

    // Insert new key
    freq_buckets_[1].push_front(key);
    cache_map_[key] = CacheNode {
        std::make_unique<CacheEntry>(value, ttl_seconds),
        1,
        freq_buckets_[1].begin()
    };
    min_freq_ = 1;
}

std::optional<std::string> LFUCache::get(const std::string& key) {
    std::scoped_lock lock(mutex_);

    auto it = cache_map_.find(key);
    if (it == cache_map_.end()) return std::nullopt;

    auto& entry = it->second.entry;
    if (entry->isExpired()) {
        remove(key);
        return std::nullopt;
    }

    entry->incrementAccessCount();
    promote(key);
    return entry->getValue();
}

void LFUCache::promote(const std::string& key) {
    auto it = cache_map_.find(key);
    if (it == cache_map_.end()) return;

    int freq = it->second.frequency;
    auto& list = freq_buckets_[freq];
    list.erase(it->second.position);

    if (list.empty()) {
        freq_buckets_.erase(freq);
        if (min_freq_ == freq) ++min_freq_;
    }

    ++it->second.frequency;
    freq_buckets_[it->second.frequency].push_front(key);
    it->second.position = freq_buckets_[it->second.frequency].begin();
}

bool LFUCache::remove(const std::string& key) {
    std::scoped_lock lock(mutex_);

    auto it = cache_map_.find(key);
    if (it == cache_map_.end()) return false;

    int freq = it->second.frequency;
    auto& list = freq_buckets_[freq];
    list.erase(it->second.position);

    if (list.empty()) {
        freq_buckets_.erase(freq);
        if (min_freq_ == freq) ++min_freq_;
    }

    cache_map_.erase(it);
    return true;
}

std::unordered_map<std::string, std::pair<std::string, std::optional<int>>> LFUCache::snapshot() const {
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

void LFUCache::clear() {
    std::scoped_lock lock(mutex_);
    cache_map_.clear();
    freq_buckets_.clear();
    min_freq_ = 0;
}

size_t LFUCache::size() const noexcept {
    std::scoped_lock lock(mutex_);
    return cache_map_.size();
}

size_t LFUCache::capacity() const noexcept {
    return max_capacity_;
}

}