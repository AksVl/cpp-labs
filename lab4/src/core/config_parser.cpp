#include "config_parser.h"
#include "exceptions.h"
#include "registry.h"
#include <iostream>

std::vector<ConfigLine *>
ConfigParser::parseToConfigLines(std::string filename) {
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

std::vector<Converter *> ConfigParser::parse(std::string filename) {
  ConverterRegistry *registry = new ConverterRegistry();
  std::vector<ConfigLine *> config = parseToConfigLines(filename);
  std::vector<Converter *> result;
  for (ConfigLine *line : config) {
    result.emplace_back(registry->createConverter(*line));
    delete line;
  }
  delete registry;
  return result;
}

void ConfigParser::checkSignature(ArgumentsParser arguments,
                                  std::string expectedSignature) {
  for (int i = 0; i < expectedSignature.length(); i++) {
    char argType = expectedSignature[i];
    switch (argType) {
    case 'd':
      try {
        arguments.getDoubleArgument(i);
      } catch (...) {
        throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
      }
      break;
    case 'i':
      try {
        arguments.getIntArgument(i);
      } catch (...) {
        throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
      }
      break;
    case 'I':
      try {
        arguments.getInputNumber(i);
      } catch (...) {
        throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
      }
    case 's':
      try {
        arguments.getStringArgument(i);
      } catch (...) {
        throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
      }
      break;
    }
  }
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

int ArgumentsParser::getInputNumber(int argumentNumber) {
  if (argumentNumber < 0 ||
      static_cast<size_t>(argumentNumber) >= args.size()) {
    throw std::out_of_range("Argument index out of range");
  }
  std::string stringArgument = this->getStringArgument(argumentNumber);
  if (stringArgument.c_str()[0] == '$') {
    return std::stoi(stringArgument.substr(1));
  }
  throw std::invalid_argument("Argument is not a number");
}