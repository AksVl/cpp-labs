#pragma once

#include "../core/config_parser.h"
#include "../core/converter.h"

class GainConverter : public Converter {
public:
  GainConverter(int startSecond, int endSecond, double gain);
  void process(Sample *mainBuffer, size_t samplesCount);
  ~GainConverter() override = default;

private:
  int64_t startSample;
  int64_t endSample;
  double gain;
};
