#pragma once
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>

class KVStore {
private:
  std::unordered_map<std::string, std::string> store;
  mutable std::shared_mutex mtx;

public:
  KVStore() = default;

  void set(const std::string &key, std::string value);

  std::optional<std::string> get(const std::string &key) const;

  bool exists(const std::string &key) const;

  bool del(const std::string &key);
};
