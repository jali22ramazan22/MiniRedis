#include "command.hpp"

Command parse(const std::string &input) {
  std::string command;
  std::vector<std::string> args;
  std::string word;

  std::istringstream iss(input);

  while (iss >> word) {
    if (command.empty()) {
      command = word;
    } else {
      args.push_back(word);
    }
  }

  std::ranges::transform(command, command.begin(),
                         [](unsigned char c) { return std::toupper(c); });

  return {command, args};
}