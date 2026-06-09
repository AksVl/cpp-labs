#pragma once
#include "config_parser.h"
#include "converter.h"
#include <functional>
#include <map>
#include <memory>

typedef struct ConverterInfo {
  std::string description;
  std::function<std::unique_ptr<Converter>(ArgumentsParser arguments)> factory;
} ConverterInfo;

class ConverterRegistry {
public:
  ConverterRegistry();
  ~ConverterRegistry();
  std::unique_ptr<Converter> createConverter(ConfigLine configLine);
  std::string getConvertersInfo();

private:
  std::map<std::string, ConverterInfo> registeredConverters;
  std::function<std::unique_ptr<Converter>(ArgumentsParser arguments)> factory;
  void registerConverters();
};