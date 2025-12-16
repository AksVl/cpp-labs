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
}

// call it from config parser, and return a vector of converters to pipeline
Converter *ConverterRegistry::createConverter(ConfigLine configLine) {
  if (registeredConverters.find(configLine.converterName) ==
      registeredConverters.end()) {
    throw ConfigException(UNREGISTERED_CONVERTER_MSG);
  }
  return registeredConverters[configLine.converterName].factory(
      configLine.arguments);
}