#pragma once

#include "../core/config_parser.h"
#include "../core/converter.h"

class MixConverter : public Converter {
public:
  MixConverter(std::string filename, int offsetSeconds);
  void process(Sample *mainInputBuffer, size_t samplesCount);
  ~MixConverter() override = default;

private:
  int64_t offsetSamples;
  WavReader *mixInput;
};
