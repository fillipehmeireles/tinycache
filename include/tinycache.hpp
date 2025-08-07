#pragma once

#include <chrono>
#include <list>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

class TinyCache {
public:
  struct Entry {
    std::string value;
    std::chrono::steady_clock::time_point expires_at;
  };

private:
  std::mutex mtx;
  size_t capacity;
  std::unordered_map<std::string,
                     std::pair<Entry, std::list<std::string>::iterator>>
      tiny_cache_map;
  std::list<std::string> lru;

public:
  TinyCache(size_t max_size);
  // TODO: set and get generic values
  void set(const std::string &key, const std::string &value,
           int ttl_seconds = -1);
  [[nodiscard]]
  std::optional<Entry> get(const std::string &key);
  void del(const std::string &key);

private:
  void evict();
  void removeExpired();
};
