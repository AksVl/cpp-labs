#pragma once
#include "wav_io.h"
#include <vector>

class Converter {
public:
  virtual void process(Sample *mainInputBuffer,
                       const std::vector<WavReader *> input,
                       size_t samplesCount) = 0;
  virtual ~Converter() = default;
  static int64_t secondsToSamples(double seconds);
  static Sample clamp16(double sample);
};