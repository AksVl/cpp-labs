#include "mix.h"
#include <cmath>
#include <cstring>
#include <iostream>

MixConverter::MixConverter(int inputForMixIndex, int offsetSeconds) {
  this->offsetSamples = secondsToSamples(offsetSeconds);
  this->inputForMixIndex = inputForMixIndex;
  currentSample = 0;
}

void MixConverter::process(Sample *mainBuffer,
                           const std::vector<WavReader *> inputs,
                           size_t samplesCount) {
  if (inputs.empty() || !mainBuffer) {
    memset(mainBuffer, 0, samplesCount * sizeof(Sample));
    currentSample += samplesCount;
    return;
  }
  bool allowMix = false;
  Sample *mixInputBuffer = inputs[inputForMixIndex - 1]->getBuffer();
  if (currentSample >= offsetSamples && !inputs[inputForMixIndex - 1]->eof()) {
    inputs[inputForMixIndex - 1]->readChunk();
    allowMix = true;
  }
  for (size_t i = 0; i < samplesCount; ++i) {
    if (allowMix) {
      double unclamped = std::round(
          static_cast<double>(mainBuffer[i] + mixInputBuffer[i]) / 2.0);
      mainBuffer[i] = clamp16(unclamped);
    }
    ++currentSample;
  }
}