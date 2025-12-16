#pragma once

#include "../core/config_parser.h"
#include "../core/converter.h"

class MuteConverter : public Converter {
public:
  MuteConverter(int startSecond, int endSecond);
  void process(const std::vector<Sample *> inputs, Sample *output,
               size_t samplesCount);
  ~MuteConverter() override = default;

private:
  int64_t startSample;
  int64_t endSample;
  int64_t currentSample = 0; // Track position in audio
};
