#include "config_parser.h"
#include "exceptions.h"
#include "registry.h"
#include <iostream>
#include <memory>

std::vector<std::unique_ptr<ConfigLine>>
ConfigParser::parseToConfigLines(std::string filename) {
  std::vector<std::unique_ptr<ConfigLine>> result;
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw IoException(UNABLE_TO_OPEN_CONFIG_FILE_MSG);
  }
  std::string line;
  int lineNum = 0;
  while (std::getline(file, line)) {
    lineNum++;
    size_t commentPos = line.find('#');
    if (commentPos != std::string::npos) {
      line = line.substr(0, commentPos);
    }

    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
      continue;
    }

    size_t end = line.find_last_not_of(" \t\r\n");
    line = line.substr(start, end - start + 1);

    if (!line.empty()) {
      result.push_back(
          std::unique_ptr<ConfigLine>(new ConfigLine(line, inputFiles)));
    }
  }

  return result;
}

std::vector<std::unique_ptr<Converter>>
ConfigParser::parse(std::string filename,
                    std::unique_ptr<ConverterRegistry> registry) {
  std::vector<std::unique_ptr<ConfigLine>> config =
      parseToConfigLines(filename);
  std::vector<std::unique_ptr<Converter>> result;
  for (auto &line : config) {
    result.emplace_back(registry->createConverter(*line));
  }
  return result;
}

double ArgumentsParser::getDoubleArgument(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw ConfigException(ARGUMENT_INDEX_OUT_OF_RANGE_MSG);
  }
  return std::stod(args[argumentNumber]);
}

int ArgumentsParser::getIntArgument(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw ConfigException(ARGUMENT_INDEX_OUT_OF_RANGE_MSG);
  }
  return std::stoi(args[argumentNumber]);
}

std::string ArgumentsParser::getStringArgument(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw ConfigException(ARGUMENT_INDEX_OUT_OF_RANGE_MSG);
  }
  return args[argumentNumber];
}

std::string ArgumentsParser::getInputFilename(int argumentNumber) {
  std::string stringArgument = this->getStringArgument(argumentNumber);
  int inputNumber;
  if (stringArgument.c_str()[0] == '$') {
    try {
      inputNumber = std::stoi(stringArgument.substr(1));
    } catch (...) {
      throw ConfigException(UNEXPECTED_INPUT_ARGUMENT_FORMAT_MSG);
    }
    if (inputNumber < 1 || inputNumber > inputFiles.size()) {
      throw ConfigException(UNEXPECTED_INPUT_ARGUMENT_FORMAT_MSG);
    }
    return inputFiles[inputNumber - 1];
  } else {
    throw ConfigException(UNEXPECTED_INPUT_ARGUMENT_FORMAT_MSG);
  }
  return "";
}