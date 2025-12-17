#include "mix.h"
#include <cmath>
#include <cstring>
#include <iostream>

MixConverter::MixConverter(int inputForMixIndex, int offsetSeconds) {
  this->offsetSamples = secondsToSamples(offsetSeconds);
  this->inputForMixIndex = inputForMixIndex;
  currentSample = 0;
}

void MixConverter::process(const std::vector<Sample *> inputs, Sample *output,
                           size_t samplesCount) {
  if (inputs.empty() || !output) {
    memset(output, 0, samplesCount * sizeof(Sample));
    currentSample += samplesCount;
    return;
  }
  Sample *inputBuffer = inputs[0];
  Sample *mixInputBuffer = inputs[inputForMixIndex - 1];
  for (size_t i = 0; i < samplesCount; ++i) {
    if (currentSample >= offsetSamples) {
      double unclamped = std::round(
          static_cast<double>(inputBuffer[i] + mixInputBuffer[i]) / 2.0);
      output[i] = clamp16(unclamped);
    } else {
      output[i] = inputBuffer[i];
    }
    ++currentSample;
  }
}