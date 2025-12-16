#include "registry.h"
#include "../converters/mute.h"
#include "exceptions.h"
#include <iostream>
#include <variant>

#define UNREGISTERED_CONVERTER_MSG "unknown converterName"
#define ARGUMENTS_SIGNATURE_MISMATCH_MSG                                       \
  "argument don't match expected signature"

ConverterRegistry::ConverterRegistry() { registerConverters(); }
ConverterRegistry::~ConverterRegistry() {}

void ConverterRegistry::registerConverters() {
  registeredConverters["mute"] = {"ii",
                                  "mutes audio between start and end seconds"};
  // Add other converters as needed
}

Converter *ConverterRegistry::createConverter(ConfigLine configLine) {
  if (registeredConverters.find(configLine.converterName) ==
      registeredConverters.end()) {
    throw ConfigException(UNREGISTERED_CONVERTER_MSG);
  }

  std::string expectedSignature =
      registeredConverters[configLine.converterName].signature;
  using ConfigArgType = std::variant<int, std::string, double, bool>;
  std::vector<ConfigArgType> args;

  for (size_t i = 0; i < expectedSignature.length(); i++) {
    char argType = expectedSignature[i];
    switch (argType) {
    case 'd':
      args.emplace_back(
          configLine.arguments.getDoubleArgument(static_cast<int>(i)));
      break;
    case 'i':
      args.emplace_back(
          configLine.arguments.getIntArgument(static_cast<int>(i)));
      break;
    case 's':
      args.emplace_back(
          configLine.arguments.getStringArgument(static_cast<int>(i)));
      break;
    default:
      throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
    }
  }

  if (configLine.converterName == "mute") {
    if (args.size() >= 2) {
      return new MuteConverter(std::get<int>(args[0]), std::get<int>(args[1]));
    } else {
      throw ConfigException("Mute converter requires 2 integer arguments");
    }
  } else if (configLine.converterName == "mix") {
    return nullptr; // TODO: Implement
  } else if (configLine.converterName == "gain") {
    return nullptr; // TODO: Implement
  }

  return nullptr;
}