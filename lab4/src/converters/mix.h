#pragma once

#include "../core/config_parser.h"
#include "../core/converter.h"

class MixConverter : public Converter {
public:
  MixConverter(int inputForMixIndex, int offsetSeconds);
  void process(Sample *mainInputBuffer, const std::vector<WavReader *> inputs,
               size_t samplesCount);
  ~MixConverter() override = default;

private:
  int64_t offsetSamples;
  int inputForMixIndex;
  int64_t currentSample = 0;
};
