#pragma once
/**
 * @file PersistenceManager.hpp
 * @brief Interface for cache save/load from disk in JSON format.
 */

#include "cache/Cache.hpp"
#include <string>
#include <memory>

namespace cacheit {

/**
 * @class PersistenceManager
 * @brief Provides disk-based save/load of cache content using JSON.
 */
class PersistenceManager {
public:
    virtual ~PersistenceManager() = default;

    /**
     * @brief Serializes and saves the cache to a file.
     * @param cache Pointer to the cache to persist.
     * @param filepath Path to save the JSON file.
     */
    virtual void save(const std::shared_ptr<Cache>& cache, const std::string& filepath) = 0;

    /**
     * @brief Loads cache entries from a file into the given cache.
     * @param cache Pointer to the cache to populate.
     * @param filepath Path to the JSON file to load.
     */
    virtual void load(const std::shared_ptr<Cache>& cache, const std::string& filepath) = 0;
};

/**
     * @brief Factory method to create a concrete JSON-based persistence manager.
     * @return A unique_ptr to the manager.
     */
    std::unique_ptr<PersistenceManager> createPersistenceManager();

}