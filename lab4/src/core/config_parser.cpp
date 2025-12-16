#include "config_parser.h"
#include "exceptions.h"
#include <iostream>

std::vector<ConfigLine *> ConfigParser::parse(std::string filename) {
  std::vector<ConfigLine *> result;
  std::ifstream file(filename);

  if (!file.is_open()) {
    throw IoException("Cannot open config file: " + filename);
  }

  std::string line;
  int lineNum = 0;

  while (std::getline(file, line)) {
    lineNum++;

    // Remove comments (starting with #)
    size_t commentPos = line.find('#');
    if (commentPos != std::string::npos) {
      line = line.substr(0, commentPos);
    }

    // Trim whitespace
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
      continue; // Empty line
    }

    size_t end = line.find_last_not_of(" \t\r\n");
    line = line.substr(start, end - start + 1);

    if (!line.empty()) {
      result.push_back(new ConfigLine(line));
    }
  }

  return result;
}

double ArgumentsParser::getDoubleArgument(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw std::out_of_range("Argument index out of range");
  }
  return std::stod(args[argumentNumber]);
}

int ArgumentsParser::getIntArgument(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw std::out_of_range("Argument index out of range");
  }
  return std::stoi(args[argumentNumber]);
}

std::string ArgumentsParser::getStringArgument(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw std::out_of_range("Argument index out of range");
  }
  return args[argumentNumber];
}