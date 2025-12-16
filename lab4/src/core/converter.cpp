#include "converter.h"

int64_t Converter::secondsToSamples(double seconds) {
  return static_cast<int64_t>(seconds * 44100);
}