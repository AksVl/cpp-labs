#pragma once
#include "gain.h"
#include "mix.h"
#include "mute.h"

#define MUTE_CONFIG_NAME "mute"
#define MUTE_HELP_MSG                                                          \
  "  mutes audio from <start> to <end> seconds\n  Usage: \n    mute <start> "  \
  "<end>"
#define MUTE_SIGNATURE "ii"

#define MIX_CONFIG_NAME "mix"
#define MIX_HELP_MSG                                                           \
  "  mixes audio from given input to first input with given offset from "      \
  "start in seconds.  "                                                        \
  "\n  Usage:\n    mix $<input_number> <offset>"
#define MIX_SIGNATURE "Ii"

#define GAIN_CONFIG_NAME "gain"
#define GAIN_HELP_MSG                                                          \
  "  multiplies audio gain by given factor from start to end seconds\n  "      \
  "Usage:\n    gain "                                                          \
  "<start> <end> <gain multiplier>"
#define GAIN_SIGNATURE "iid"