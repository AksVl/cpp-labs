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
    // Just clear output if no input
    memset(output, 0, samplesCount * sizeof(Sample));
    currentSample += samplesCount;
    return;
  }

  Sample *inputBuffer = inputs[0]; // Use first input

  for (size_t i = 0; i < samplesCount; ++i) {
    if (currentSample >= startSample && currentSample < endSample) {
      output[i] = 0; // Mute: set to silence
    } else {
      output[i] = inputBuffer[i]; // Copy input
    }
    ++currentSample;
  }
}