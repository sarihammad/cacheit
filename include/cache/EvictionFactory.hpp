#pragma once
/**
 * @file EvictionFactory.hpp
 * @brief Factory for constructing cache instances based on eviction strategy.
 */

#include "EvictionPolicy.hpp"
#include <memory>
#include <stdexcept>

namespace cacheit {

/**
 * @class EvictionFactory
 * @brief Constructs the appropriate cache based on the selected eviction policy.
 */
class EvictionFactory {
public:
    /**
     * @brief Creates a cache wrapped in an EvictionPolicy interface.
     * @param type The eviction strategy to use.
     * @param capacity The capacity of the cache.
     * @return A shared pointer to the EvictionPolicy abstraction.
     */
    static std::shared_ptr<EvictionPolicy> create(EvictionType type, size_t capacity);
};

}