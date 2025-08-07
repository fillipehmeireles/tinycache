#include "tinycache.hpp"

#include <print>

TinyCache::TinyCache(size_t max_size) : capacity{max_size} {}

void TinyCache::set(const std::string &key, const std::string &value,
                    int ttl_seconds) {
  if (auto k = tiny_cache_map.find(key); k != tiny_cache_map.end()) {
    std::scoped_lock<std::mutex> lock(mtx);

    lru.splice(lru.begin(), lru, k->second.second);

    k->second.first = Entry{.value = value,
                            .expires_at = std::chrono::steady_clock::now() +
                                          std::chrono::seconds(ttl_seconds)};

    return;
  }

  if (lru.size() == capacity) {
    evict();
  }
  std::chrono::seconds cache_duration(ttl_seconds);
  std::chrono::steady_clock::time_point cache_expires_at =
      std::chrono::steady_clock::now() + cache_duration;
  Entry new_entry = {value, cache_expires_at};

  lru.push_front(key);
  tiny_cache_map[key] = {new_entry, lru.begin()};
}

void TinyCache::evict() {
  std::scoped_lock<std::mutex> lock(mtx);
  const auto &lru_key = lru.back();
  tiny_cache_map.erase(lru_key);
  lru.pop_back();
}

std::optional<TinyCache::Entry> TinyCache::get(const std::string &key) {
  if (auto k = tiny_cache_map.find(key); k != tiny_cache_map.end()) {
    std::pair<Entry, std::list<std::string>::iterator> p = k->second;
    return p.first;
  }

  return std::nullopt;
}

// TODO throw error if key doesnt exist
void TinyCache::del(const std::string &key) {
  if (auto k = tiny_cache_map.find(key); k != tiny_cache_map.end()) {
    lru.remove(k->first);
    tiny_cache_map.erase(k->first);
  }
}
