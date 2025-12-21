#include "registry.h"
#include "../converters/converters.h"
#include "exceptions.h"
#include <iostream>
#include <variant>

ConverterRegistry::ConverterRegistry() { registerConverters(); }
ConverterRegistry::~ConverterRegistry() {}

void ConverterRegistry::registerConverters() {
  registeredConverters[MUTE_CONFIG_NAME] = {
      MUTE_SIGNATURE, MUTE_HELP_MSG, factory = [](ArgumentsParser arguments) {
        ConfigParser::checkSignature(arguments, MUTE_SIGNATURE);
        return new MuteConverter(arguments.getIntArgument(0),
                                 arguments.getIntArgument(1));
      }};

  registeredConverters[MIX_CONFIG_NAME] = {
      MIX_SIGNATURE, MIX_HELP_MSG, factory = [](ArgumentsParser arguments) {
        ConfigParser::checkSignature(arguments, MIX_SIGNATURE);
        return new MixConverter(arguments.getInputReader(0),
                                arguments.getIntArgument(1));
      }};
  registeredConverters[GAIN_CONFIG_NAME] = {
      GAIN_SIGNATURE, GAIN_HELP_MSG, factory = [](ArgumentsParser arguments) {
        ConfigParser::checkSignature(arguments, GAIN_SIGNATURE);
        return new GainConverter(arguments.getIntArgument(0),
                                 arguments.getIntArgument(1),
                                 arguments.getDoubleArgument(2));
      }};
}

Converter *ConverterRegistry::createConverter(ConfigLine configLine) {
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