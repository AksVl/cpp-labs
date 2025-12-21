#pragma once
#include "registry.h"
#include "wav_io.h"
#include <string>
#include <vector>

class ArgumentsParser;
class Converter;

class Pipeline {
public:
  Pipeline(std::string configFile, std::string outputFile,
           std::vector<std::string> inputFiles, ConverterRegistry *registry);
  ~Pipeline();
  void process();

private:
  std::vector<Converter *> converters;
  WavReader *input;
  WavWritter *output;
};