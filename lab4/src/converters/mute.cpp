#include "mute.h"
#include <cstring>
#include <iostream>

MuteConverter::MuteConverter(int startSecond, int endSecond) {
  startSample = secondsToSamples(startSecond);
  endSample = secondsToSamples(endSecond);
  currentSample = 0;
}

void MuteConverter::process(Sample *mainBuffer,
                            const std::vector<WavReader *> inputs,
                            size_t samplesCount) {
  if (inputs.empty() || !mainBuffer) {
    memset(mainBuffer, 0, samplesCount * sizeof(Sample));
    currentSample += samplesCount;
    return;
  }
  for (size_t i = 0; i < samplesCount; ++i) {
    if (currentSample >= startSample && currentSample < endSample) {
      mainBuffer[i] = 0;
    }
    ++currentSample;
  }
}