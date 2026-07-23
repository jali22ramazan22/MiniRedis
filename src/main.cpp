#include "command.hpp"
#include "dispatcher.hpp"
#include "kvstore.hpp"
#include "server.hpp"
#include <iostream>
#include <string>

constexpr int PORT_NUMBER = 6380;

int main() {
  KVStore store;
  Server server = Server(PORT_NUMBER, store);

  if (!server.start()) {
    std::cerr << "Error in starting server";
    return 1;
  }
  server.run();
  return 0;
}