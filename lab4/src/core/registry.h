#pragma once
#include "config_parser.h"
#include "converter.h"
#include <map>

typedef struct ConverterInfo {
  std::string signature;
  std::string description;
} ConverterInfo;

class ConverterRegistry {
public:
  ConverterRegistry();
  ~ConverterRegistry();
  Converter *createConverter(ConfigLine configLine);

private:
  std::map<std::string, ConverterInfo> registeredConverters;
  void registerConverters();
};