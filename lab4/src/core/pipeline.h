#pragma once
#include "wav_io.h"
#include <string>
#include <vector>

class ArgumentsParser;
class Converter;

class Pipeline {
public:
  Pipeline(std::string configFile, std::string outputFile,
           std::vector<std::string> inputFiles);
  ~Pipeline();
  void process();

private:
  std::vector<WavReader *> inputs;
  std::vector<Converter *> converters;
  WavWritter *output;

  void processChunk(std::vector<Sample *> inputs, Sample *output,
                    size_t length);
};