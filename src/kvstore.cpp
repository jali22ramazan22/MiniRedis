#include "kvstore.hpp"

void KVStore::set(const std::string &key, std::string value) {
  std::unique_lock<std::shared_mutex> lock(mtx);
  store[key] = std::move(value);
}

std::optional<std::string> KVStore::get(const std::string &key) const {
  std::shared_lock<std::shared_mutex> lock(mtx);
  auto it = store.find(key);
  if (it == store.end()) {
    return std::nullopt;
  }
  return it->second;
}

bool KVStore::exists(const std::string &key) const {
  std::shared_lock<std::shared_mutex> lock(mtx);
  return store.contains(key);
}

bool KVStore::del(const std::string &key) {
  std::unique_lock<std::shared_mutex> lock(mtx);
  return store.erase(key) > 0;
}