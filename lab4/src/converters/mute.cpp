#include "mute.h"
#include <cstring>

MuteConverter::MuteConverter(int startSecond, int endSecond) {
  startSample = secondsToSamples(startSecond);
  endSample = secondsToSamples(endSecond);
  currentSample = 0;
}

void MuteConverter::process(const std::vector<Sample *> inputs, Sample *output,
                            size_t samplesCount) {
  if (inputs.empty() || !output) {
    memset(output, 0, samplesCount * sizeof(Sample));
    currentSample += samplesCount;
    return;
  }
  Sample *inputBuffer = inputs[0];
  for (size_t i = 0; i < samplesCount; ++i) {
    if (currentSample >= startSample && currentSample < endSample) {
      output[i] = 0;
    } else {
      output[i] = inputBuffer[i];
    }
    ++currentSample;
  }
}