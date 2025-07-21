#include "cache/CacheEntry.hpp"
#include "utils/TimeUtils.hpp"

namespace cacheit {

CacheEntry::CacheEntry(std::string value, std::optional<int> ttl_seconds)
    : value_(std::move(value)),
      ttl_seconds_(ttl_seconds),
      created_at_(TimeUtils::nowSteady()) {}

const std::string& CacheEntry::getValue() const noexcept {
    return value_;
}

void CacheEntry::incrementAccessCount() noexcept {
    ++access_count_;
}

int CacheEntry::getAccessCount() const noexcept {
    return access_count_;
}

bool CacheEntry::isExpired() const noexcept {
    if (!ttl_seconds_) return false;
    auto now = TimeUtils::nowSteady();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - created_at_).count();
    return elapsed >= *ttl_seconds_;
}

std::optional<int> CacheEntry::getTTL() const noexcept {
    return ttl_seconds_;
}

std::chrono::steady_clock::time_point CacheEntry::getCreatedAt() const noexcept {
    return created_at_;
}

}