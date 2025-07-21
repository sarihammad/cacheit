#include "persistence/PersistenceManager.hpp"
#include "cache/Cache.hpp"
#include "persistence/FileUtils.hpp"
#include <nlohmann/json.hpp>
#include <fstream>

namespace cacheit {

using json = nlohmann::json;

/**
 * @class JsonPersistenceManager
 * @brief Concrete implementation of PersistenceManager using JSON serialization.
 */
class JsonPersistenceManager : public PersistenceManager {
public:
    void save(const std::shared_ptr<Cache>& cache, const std::string& filepath) override {
        json j;
        const auto snapshot = cache->snapshot();
        for (const auto& [key, value_ttl] : snapshot) {
            const auto& [value, ttl] = value_ttl;
            j[key]["value"] = value;
            j[key]["ttl"] = ttl.has_value() ? json(ttl.value()) : json(nullptr);
        }
        std::ofstream out(filepath);
        if (!out) throw std::runtime_error("Cannot open file for writing: " + filepath);
        out << j.dump(4);
    }

    void load(const std::shared_ptr<Cache>& cache, const std::string& filepath) override {
        std::ifstream in(filepath);
        if (!in) throw std::runtime_error("Cannot open file for reading: " + filepath);
        json j;
        in >> j;

        for (const auto& item : j.items()) {
            const std::string& key = item.key();
            const auto& val = item.value();
            std::string value = val["value"];
            std::optional<int> ttl = std::nullopt;
            if (val.contains("ttl") && !val["ttl"].is_null()) {
                ttl = val["ttl"];
            }
            cache->put(key, value, ttl);
        }
    }
};

std::unique_ptr<PersistenceManager> createPersistenceManager() {
    return std::make_unique<JsonPersistenceManager>();
}

}