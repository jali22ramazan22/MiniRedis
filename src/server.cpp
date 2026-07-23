#include "server.hpp"
#include "command.hpp"
#include "dispatcher.hpp"
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
constexpr int NUMBER_OF_WAITERS = 5;
static const std::string welcome =
    "+---------------------------------------+\r\n"
    "|   Welcome to Mini-Redis (C++ Edition) |\r\n"
    "|   Type PING, SET <k> <v>, or GET <k>  |\r\n"
    "+---------------------------------------+\r\n";

Server::Server(int port_, KVStore &store_)
    : port(port_), store(store_), sock(-1) {}

bool Server::start() {
  this->sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0)
    return false;
  int opt = 1;
  setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  struct sockaddr_in address {};
  address.sin_family = AF_INET;
  address.sin_port = htons(port);
  address.sin_addr.s_addr = INADDR_ANY;

  if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
    std::cerr << "Could not bind" << std::endl;
    close(sock);
    sock = -1;
    return false;
  }

  if (listen(sock, NUMBER_OF_WAITERS) < 0) {
    std::cerr << "Listen failed" << std::endl;
    close(sock);
    sock = -1;
    return false;
  }

  std::cout << "Waiting for nc on port " << port << "..." << std::endl;
  return true;
}

void Server::handle_client(int client_fd) {
  std::cout << "Client connected!" << std::endl;
  write(client_fd, welcome.c_str(), welcome.size());

  char buffer[1024];
  while (true) {
    ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
      std::cout << "Client disconnected" << std::endl;
      break;
    }
    buffer[bytes_read] = '\0';
    std::cout << "Got from nc: " << buffer;

    std::istringstream iss = std::istringstream(buffer);
    std::string line;

    while (std::getline(iss, line)) {
      if (!line.empty() && line.back() == '\r') {
        line.pop_back();
      }

      if (line.empty())
        continue;

      Command cmd = parse(line);
      std::string result = execute(cmd, store) + "\n";
      write(client_fd, result.c_str(), result.size());
    }
  }
  close(client_fd);
}

void Server::run() {
  while (true) {
    int client_fd = accept(sock, nullptr, nullptr);
    if (client_fd < 0) {
      std::cerr << "Accept failed" << std::endl;
      continue;
    }
    std::thread(&Server::handle_client, this, client_fd).detach();
  }
}

Server::~Server() {
  if (sock >= 0)
    close(sock);
}