#include "mix.h"
#include "../core/exceptions.h"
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
  bool allowMix = false;
  if (inputs.size() < inputForMixIndex) {
    throw ConfigException(MISSING_CONFIG_STATED_INPUT_MSG);
  }
  if(inputForMixIndex == 1){
      throw ConfigException(UNABLE_TO_USE_MAIN_INPUT_AS_SECONDARY_MSG);
  }
  if (currentSample >= offsetSamples && !inputs[inputForMixIndex - 1]->eof()) {
    if (inputs[inputForMixIndex - 1]->getPosition() <=
        currentSample - offsetSamples) {
      inputs[inputForMixIndex - 1]->readChunk();
    }
    allowMix = true;
  }
  Sample *mixInputBuffer = inputs[inputForMixIndex - 1]->getBuffer();
  for (size_t i = 0; i < samplesCount; ++i) {
    if (allowMix) {
      double unclamped = std::round(
          static_cast<double>(mainBuffer[i] + mixInputBuffer[i]) / 2.0);
      mainBuffer[i] = clamp16(unclamped);
    }
    currentSample++;
  }
}