#include "converter.h"
#include <limits>

int64_t Converter::secondsToSamples(double seconds) {
  // fuck 44100, this should be a constant
  return static_cast<int64_t>(seconds * 44100);
}

Sample Converter::clamp16(double sample) {
  if (sample < std::numeric_limits<Sample>::min()) {
    return std::numeric_limits<Sample>::min();
  } else if (sample > std::numeric_limits<Sample>::max()) {
    return std::numeric_limits<Sample>::max();
  } else {
    return static_cast<Sample>(sample);
  }
}