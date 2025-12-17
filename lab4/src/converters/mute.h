#pragma once

#include "../core/config_parser.h"
#include "../core/converter.h"

class MuteConverter : public Converter {
public:
  MuteConverter(int startSecond, int endSecond);
  void process(Sample *mainBuffer, const std::vector<WavReader *> inputs,
               size_t samplesCount);
  ~MuteConverter() override = default;

private:
  int64_t startSample;
  int64_t endSample;
  int64_t currentSample = 0;
};
