#pragma once
#include "config_parser.h"
#include "converter.h"
#include <functional>
#include <map>

typedef struct ConverterInfo {
  std::string signature;
  std::string description;
  std::function<Converter *(ArgumentsParser arguments)> factory;
} ConverterInfo;

class ConverterRegistry {
public:
  ConverterRegistry();
  ~ConverterRegistry();
  Converter *createConverter(ConfigLine configLine);
  std::string getConvertersInfo();

private:
  std::map<std::string, ConverterInfo> registeredConverters;
  std::function<Converter *(ArgumentsParser arguments)> factory;
  void registerConverters();
};