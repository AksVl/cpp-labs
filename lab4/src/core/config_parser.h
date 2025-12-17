#pragma once
#include "converter.h"
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

class ArgumentsParser {
public:
  ArgumentsParser(std::string line) {
    size_t start = 0;
    while (start < line.length()) {
      size_t end = line.find(' ', start);
      if (end == std::string::npos) {
        end = line.length();
      }

      if (end > start) {
        std::string arg = line.substr(start, end - start);
        args.push_back(arg);
      }

      start = end + 1;
    }
  }

  ~ArgumentsParser(){};
  double getDoubleArgument(int argumentNumber);
  int getIntArgument(int argumentNumber);
  std::string getStringArgument(int argumentNumber);
  int getInputNumber(int argumentNumber);
  size_t size() const { return args.size(); }

private:
  std::vector<std::string> args;
};

typedef struct ConfigLine {
  std::string converterName;
  ArgumentsParser arguments;

  ConfigLine(std::string line) : arguments("") {
    size_t spacePos = line.find(' ');
    if (spacePos != std::string::npos) {
      converterName = line.substr(0, spacePos);
      arguments = ArgumentsParser(line.substr(spacePos + 1));
    } else {
      converterName = line;
    }
  }
} ConfigLine;

class ConfigParser {
public:
  ConfigParser() {}
  ~ConfigParser(){};
  std::vector<Converter *> parse(std::string filename);
  static void checkSignature(ArgumentsParser arguments,
                             std::string expectedSignature);

private:
  std::vector<ConfigLine *> parseToConfigLines(std::string filename);
};