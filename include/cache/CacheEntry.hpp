#pragma once
/**
 * @file CacheEntry.hpp
 * @brief Defines a cache entry storing a value with TTL and access metadata.
 */

#include <string>
#include <chrono>
#include <optional>

namespace cacheit {

/**
 * @class CacheEntry
 * @brief Represents an individual cache entry including TTL and access count metadata.
 */
class CacheEntry {
public:
    /**
     * @brief Constructs a CacheEntry with a value and optional TTL.
     * @param value The value to be cached.
     * @param ttl_seconds Optional TTL in seconds. If not set, entry never expires.
     */
    explicit CacheEntry(std::string value, std::optional<int> ttl_seconds = std::nullopt);

    /**
     * @brief Retrieves the stored value.
     * @return Reference to the string value.
     */
    [[nodiscard]] const std::string& getValue() const noexcept;

    /**
     * @brief Increments the internal access counter (used by LFU).
     */
    void incrementAccessCount() noexcept;

    /**
     * @brief Retrieves the current access count.
     * @return Integer count of accesses.
     */
    [[nodiscard]] int getAccessCount() const noexcept;

    /**
     * @brief Checks if the entry is expired based on TTL.
     * @return True if expired, false otherwise.
     */
    [[nodiscard]] bool isExpired() const noexcept;

    /**
     * @brief Gets the original TTL.
     * @return Optional TTL in seconds.
     */
    [[nodiscard]] std::optional<int> getTTL() const noexcept;

    /**
     * @brief Gets the creation timestamp.
     * @return std::chrono::steady_clock::time_point when the entry was created.
     */
    [[nodiscard]] std::chrono::steady_clock::time_point getCreatedAt() const noexcept;

private:
    std::string value_;
    int access_count_{0};
    std::optional<int> ttl_seconds_;
    std::chrono::steady_clock::time_point created_at_;
};

}