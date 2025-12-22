#pragma once
#include "converter.h"
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class ConverterRegistry;

class ArgumentsParser {
public:
  ArgumentsParser(std::string line, std::vector<std::string> inputFiles) {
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
    this->inputFiles = inputFiles;
  }
  ~ArgumentsParser(){};
  double getDoubleArgument(int argumentNumber);
  int getIntArgument(int argumentNumber);
  std::string getStringArgument(int argumentNumber);
  std::string getInputFilename(int argumentNumber);
  size_t size() const { return args.size(); }

private:
  std::vector<std::string> args;
  std::vector<std::string> inputFiles;
};

typedef struct ConfigLine {
  std::string converterName;
  ArgumentsParser arguments;

  ConfigLine(std::string line, std::vector<std::string> inputFiles)
      : arguments("", inputFiles) {
    size_t spacePos = line.find(' ');
    if (spacePos != std::string::npos) {
      converterName = line.substr(0, spacePos);
      arguments = ArgumentsParser(line.substr(spacePos + 1), inputFiles);
    } else {
      converterName = line;
    }
  }
} ConfigLine;

class ConfigParser {
public:
  ConfigParser(std::vector<std::string> inputFiles) {
    this->inputFiles = inputFiles;
  }
  ~ConfigParser(){};
  std::vector<std::unique_ptr<Converter>> parse(std::string filename,
                                                ConverterRegistry *registry);
  static void checkSignature(ArgumentsParser arguments,
                             std::string expectedSignature);

private:
  std::vector<std::string> inputFiles;
  std::vector<std::unique_ptr<ConfigLine>>
  parseToConfigLines(std::string filename);
};