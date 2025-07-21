#include "utils/CacheSweeper.hpp"
#include "utils/Logger.hpp"
#include <iostream>
#include <mutex>

namespace cacheit {

CacheSweeper::CacheSweeper(std::shared_ptr<Cache> cache, std::chrono::seconds interval)
    : cache_(std::move(cache)),
      interval_(interval),
      running_(true),
      thread_(&CacheSweeper::run, this) {
        Logger::log(LogLevel::INFO, "CacheSweeper started.");
      }

CacheSweeper::~CacheSweeper() {
    stop();
    if (thread_.joinable()) {
        thread_.join();
    }
    Logger::log(LogLevel::INFO, "CacheSweeper stopped.");
}

void CacheSweeper::stop() {
    {
        std::scoped_lock lock(cv_mutex_);
        running_ = false;
    }
    cv_.notify_one();
}

void CacheSweeper::run() {
    std::unique_lock lock(cv_mutex_);

    while (running_) {
        cv_.wait_for(lock, interval_, [this]() { return !running_; });

        if (!running_) break;

        auto snapshot = cache_->snapshot();
        int expired_count = 0;

        for (const auto& [key, value_ttl] : snapshot) {
            if (cache_->get(key) == std::nullopt) {
                cache_->remove(key);
                ++expired_count;
            }
        }

        if (expired_count > 0) {
            Logger::log(LogLevel::INFO, "[CacheSweeper] Removed " + std::to_string(expired_count) + " expired entries.");
        }
    }
}

} // namespace cacheit