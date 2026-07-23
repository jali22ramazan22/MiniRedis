#include "dispatcher.hpp"

std::string execute(const Command &cmd, KVStore &store) {
  if (cmd.name.empty()) {
    return "";
  }

  // --- HELP ---
  if (cmd.name == "HELP") {
    return "Available commands:\n"
           "  PING               - Returns PONG\n"
           "  GET <key>          - Get value by key\n"
           "  SET <key> <value>  - Set key-value pair\n"
           "  EXISTS <key>       - Check if key exists (returns 1 or 0)\n"
           "  DEL <key>          - Delete key (returns 1 or 0)\n"
           "  HELP               - Display this help message";
  }

  // --- PING ---
  if (cmd.name == "PING") {
    return "PONG";
  }

  // --- GET <key> ---
  if (cmd.name == "GET") {
    if (cmd.args.size() != 1) {
      return "ERR wrong number of arguments for 'GET'";
    }

    auto val = store.get(cmd.args[0]);
    if (!val.has_value()) {
      return "(nil)";
    }
    return val.value();
  }

  // --- SET <key> <value> ---
  if (cmd.name == "SET") {
    if (cmd.args.size() != 2) {
      return "ERR wrong number of arguments for 'SET'";
    }

    store.set(cmd.args[0], cmd.args[1]);
    return "OK";
  }

  // --- DEL <key> ---
  if (cmd.name == "DEL") {
    if (cmd.args.size() != 1) {
      return "ERR wrong number of arguments for 'DEL'";
    }

    bool deleted = store.del(cmd.args[0]);
    return deleted ? "1" : "0";
  }

  // --- EXISTS <key> ---
  if (cmd.name == "EXISTS") {
    if (cmd.args.size() != 1) {
      return "ERR wrong number of arguments for 'EXISTS'";
    }

    bool exists = store.exists(cmd.args[0]);
    return exists ? "1" : "0";
  }

  return "ERR unknown command '" + cmd.name + "'";
}