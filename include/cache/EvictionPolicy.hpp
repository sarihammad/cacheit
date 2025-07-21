#pragma once
/**
 * @file EvictionPolicy.hpp
 * @brief Defines a strategy interface for pluggable eviction policies.
 */

#include "cache/Cache.hpp"
#include <memory>

namespace cacheit {

/**
 * @enum class EvictionType
 * @brief Supported cache eviction strategies.
 */
enum class EvictionType {
    LRU,
    LFU
};

/**
 * @class EvictionPolicy
 * @brief Strategy interface that abstracts over LRU and LFU cache implementations.
 */
class EvictionPolicy {
public:
    virtual ~EvictionPolicy() = default;

    /**
     * @brief Get the internal cache interface.
     * @return A pointer to a concrete cache (LRU or LFU).
     */
    virtual std::shared_ptr<Cache> getCache() = 0;
};

}