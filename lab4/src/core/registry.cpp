#include "registry.h"
#include "../converters/converters.h"
#include "exceptions.h"
#include <iostream>
#include <memory>
#include <variant>

ConverterRegistry::ConverterRegistry() { registerConverters(); }
ConverterRegistry::~ConverterRegistry() {}

void ConverterRegistry::registerConverters() {
  registeredConverters[MUTE_CONFIG_NAME] = {
      MUTE_HELP_MSG, factory = [](ArgumentsParser arguments) {
        try {
          return std::unique_ptr<Converter>(new MuteConverter(
              arguments.getIntArgument(0), arguments.getIntArgument(1)));
        } catch (...) {
          throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
        }
      }};

  registeredConverters[MIX_CONFIG_NAME] = {
      MIX_HELP_MSG, factory = [](ArgumentsParser arguments) {
        try {
          return std::unique_ptr<Converter>(new MixConverter(
              arguments.getInputFilename(0), arguments.getIntArgument(1)));
        } catch (...) {
          throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
        }
      }};
  registeredConverters[GAIN_CONFIG_NAME] = {
      GAIN_HELP_MSG, factory = [](ArgumentsParser arguments) {
        try {
          return std::unique_ptr<Converter>(new GainConverter(
              arguments.getIntArgument(0), arguments.getIntArgument(1),
              arguments.getDoubleArgument(2)));
        } catch (...) {
          throw ConfigException(ARGUMENTS_SIGNATURE_MISMATCH_MSG);
        }
      }};
}

std::unique_ptr<Converter>
ConverterRegistry::createConverter(ConfigLine configLine) {
  if (registeredConverters.find(configLine.converterName) ==
      registeredConverters.end()) {
    throw ConfigException(UNREGISTERED_CONVERTER_MSG);
  }
  return registeredConverters[configLine.converterName].factory(
      configLine.arguments);
}

std::string ConverterRegistry::getConvertersInfo() {
  std::string result;
  for (auto &pair : this->registeredConverters) {
    std::string converterName = pair.first;
    result += converterName;
    result += ": \n";
    result += this->registeredConverters[converterName].description;
    result += "\n";
  }
  return result;
}