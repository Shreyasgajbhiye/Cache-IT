#include "ThreadSafeCache.h"
#include <mutex> // <-- ADDED THIS LINE

ThreadSafeCache::ThreadSafeCache() {}

void ThreadSafeCache::put(const std::string& key, const std::string& value) {
    // Acquire an exclusive (write) lock.
    // No other thread can read or write while this is held.
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    m_cache[key] = value;
}

std::optional<std::string> ThreadSafeCache::get(const std::string& key) {
    // Acquire a shared (read) lock.
    // Other threads can also acquire shared locks (read) at the same time.
    std::shared_lock<std::shared_mutex> lock(m_mutex);
    auto it = m_cache.find(key);
    if (it != m_cache.end()) {
        return it->second;
    }
    return std::nullopt; // C++17
}

bool ThreadSafeCache::del(const std::string& key) {
    // Acquire an exclusive (write) lock.
    std::unique_lock<std::shared_mutex> lock(m_mutex);
    auto it = m_cache.find(key);
    if (it != m_cache.end()) {
        m_cache.erase(it);
        return true;
    }
    return false;
}

