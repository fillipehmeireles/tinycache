#pragma once

#include <unordered_map>
#include <list>
#include <chrono>
#include <mutex>
#include <string>
#include <optional>

class TinyCache {
private:
    struct Entry {
        std::string value;
        std::chrono::steady_clock::time_point expires_at;
    };

    std::mutex mtx;
    size_t capacity;
    std::unordered_map<std::string, std::pair<Entry, std::list<std::string>::iterator>> tiny_cache_map;
    std::list<std::string> lru;

    void evict();
    void removeExpired();
public:
    TinyCache(size_t max_size);

    // TODO: set and get generic values
    void set(const std::string& key, const std::string& value, int ttl_seconds = -1);

    [[nodiscard]]
    std::optional<Entry> get(const std::string& key);

    void del(const std::string& key);

};
