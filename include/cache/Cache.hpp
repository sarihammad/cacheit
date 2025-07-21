#pragma once
/**
 * @file Cache.hpp
 * @brief Defines the abstract interface for a cache with common operations.
 */

#include <string>
#include <optional>
#include <unordered_map>
#include <utility>

namespace cacheit {

/**
 * @class Cache
 * @brief Abstract base class for all cache implementations.
 *        Supports TTL, insertion, retrieval, and removal operations.
 */
class Cache {
public:
    virtual ~Cache() = default;

    /**
     * @brief Inserts or updates a key with the given value and optional TTL.
     * @param key The key to insert.
     * @param value The value to associate with the key.
     * @param ttl_seconds Optional TTL in seconds. If unset, the item never expires.
     */
    virtual void put(const std::string& key,
                     const std::string& value,
                     std::optional<int> ttl_seconds = std::nullopt) = 0;

    /**
     * @brief Retrieves the value associated with a key.
     * @param key The key to lookup.
     * @return The value if found and not expired, else std::nullopt.
     */
    [[nodiscard]]
    virtual std::optional<std::string> get(const std::string& key) = 0;

    /**
     * @brief Removes a key and its associated value from the cache.
     * @param key The key to remove.
     * @return True if the key existed and was removed, false otherwise.
     */
    virtual bool remove(const std::string& key) = 0;

    /**
     * @brief Clears the entire cache.
     */
    virtual void clear() = 0;

    /**
     * @brief Returns all key-value-ttl pairs in the cache.
     * @return Map from key → (value, ttl).
     */
    [[nodiscard]]
    virtual std::unordered_map<std::string, std::pair<std::string, std::optional<int>>> snapshot() const = 0;

    /**
     * @brief Returns the current size of the cache (number of items).
     * @return The number of active items in the cache.
     */
    [[nodiscard]]
    virtual size_t size() const noexcept = 0;

    /**
     * @brief Returns the maximum capacity of the cache.
     * @return The max number of entries this cache can hold.
     */
    [[nodiscard]]
    virtual size_t capacity() const noexcept = 0;
};

}