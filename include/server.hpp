#pragma once
#include <kvstore.hpp>

class Server {
private:
  int port;
  int sock;
  KVStore &store;
  void handle_client(int client_fd);

public:
  Server(int port_, KVStore &store_);
  Server(const Server &) = delete;
  Server &operator=(const Server &) = delete; // rule of five
  bool start();

  void run();

  ~Server();
};
