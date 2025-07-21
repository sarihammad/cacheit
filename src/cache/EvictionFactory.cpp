#include "cache/EvictionFactory.hpp"
#include "cache/LRUCache.hpp"
#include "cache/LFUCache.hpp"

namespace cacheit {

/**
 * @class ConcreteEvictionPolicy
 * @brief Template wrapper for plugging any Cache implementation into the EvictionPolicy interface.
 */
template <typename CacheImpl>
class ConcreteEvictionPolicy : public EvictionPolicy {
public:
    explicit ConcreteEvictionPolicy(size_t capacity)
        : cache_(std::make_shared<CacheImpl>(capacity)) {}

    std::shared_ptr<Cache> getCache() override {
        return cache_;
    }

private:
    std::shared_ptr<Cache> cache_;
};

std::shared_ptr<EvictionPolicy> EvictionFactory::create(EvictionType type, size_t capacity) {
    switch (type) {
        case EvictionType::LRU:
            return std::make_shared<ConcreteEvictionPolicy<LRUCache>>(capacity);
        case EvictionType::LFU:
            return std::make_shared<ConcreteEvictionPolicy<LFUCache>>(capacity);
        default:
            throw std::invalid_argument("Unsupported eviction type");
    }
}

}