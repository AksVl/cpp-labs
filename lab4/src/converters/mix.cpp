#include "mix.h"
#include "../core/exceptions.h"
#include <cmath>
#include <cstring>
#include <iostream>

MixConverter::MixConverter(WavReader *reader, int offsetSeconds) {
  // redo to do get reader and working with reader
  this->offsetSamples = secondsToSamples(offsetSeconds);
  this->mixInput = reader;
  currentSample = 0;
}

void MixConverter::process(Sample *mainBuffer, size_t samplesCount) {
  bool allowMix = false;
  if (!mixInput) {
    throw ConfigException(MISSING_CONFIG_STATED_INPUT_MSG);
  }
  if (currentSample >= offsetSamples && !mixInput->eof()) {
    if (mixInput->getPosition() <= currentSample - offsetSamples) {
      mixInput->readChunk();
    }
    allowMix = true;
  }
  Sample *mixInputBuffer = mixInput->getBuffer();
  for (size_t i = 0; i < samplesCount; ++i) {
    if (allowMix) {
      double unclamped = std::round(
          static_cast<double>(mainBuffer[i] + mixInputBuffer[i]) / 2.0);
      mainBuffer[i] = clamp16(unclamped);
    }
    currentSample++;
  }
}