#pragma once

#include <string>
#include <unordered_map>
#include <shared_mutex>
#include <optional>

/*
* ThreadSafeCache
* * This class is the heart of our data store.
* It wraps a std::unordered_map with a std::shared_mutex.
* This allows:
* - Multiple threads (clients) to read data (GET) simultaneously.
* - Only one thread to write data (PUT, DEL) at a time.
* This is much more performant than a simple std::mutex.
*/
class ThreadSafeCache {
public:
    ThreadSafeCache();

    // Sets a key-value pair
    void put(const std::string& key, const std::string& value);

    // Gets a value by key.
    // Returns std::optional<std::string> to safely handle non-existent keys.
    std::optional<std::string> get(const std::string& key);

    // Deletes a key
    bool del(const std::string& key);

private:
    std::unordered_map<std::string, std::string> m_cache;
    mutable std::shared_mutex m_mutex; // The read-write mutex
};
