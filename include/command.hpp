#pragma once

#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

struct Command {
  std::string name;
  std::vector<std::string> args;
};

Command parse(const std::string &input);
