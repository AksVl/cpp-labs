#include "gain.h"
#include <cstring>
#include <iostream>

GainConverter::GainConverter(int startSecond, int endSecond, double gain) {
  startSample = secondsToSamples(startSecond);
  endSample = secondsToSamples(endSecond);
  this->gain = gain;
  currentSample = 0;
}

void GainConverter::process(Sample *mainBuffer, size_t samplesCount) {
  for (size_t i = 0; i < samplesCount; i++) {
    if (currentSample >= startSample && currentSample < endSample) {
      mainBuffer[i] = clamp16(static_cast<double>(mainBuffer[i]) * gain);
    }
    currentSample++;
  }
}