#pragma once
#include "registry.h"
#include "wav_io.h"
#include <memory>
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
  std::vector<std::unique_ptr<Converter>> converters;
  std::unique_ptr<WavReader> input;
  std::unique_ptr<WavWriter> output;
};