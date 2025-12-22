#include "sound_processor.h"
#include "exceptions.h"
#include "pipeline.h"
#include "registry.h"
#include <algorithm>
#include <iostream>
#include <memory>

#define HELP_MESSAGE                                                           \
  "Usage:\n  sound_processor -c <config.txt> <output.wav> <input1.wav> "       \
  "[<input2.wav> ...]\n  sound_processor -h | --help\nOptions:\n  -c "         \
  "<config>    Configuration file with processing pipeline\n  <output.wav>   " \
  "Output WAV file name\n  <input*.wav>   One or more input WAV files\n  -h, " \
  "--help     Show this help message\n"

#define SAVED_TO_MSG "Saved to: "
#define AVAILABLE_CONVERTERS_MSG "\nAvailable converters:\n"

SoundProcessor::SoundProcessor(int argc, char *argv[]) {
  if (argc < 2) {
    throw CmdlineException(NO_ARGUMENTS_MSG);
  }
  this->registry = std::unique_ptr<ConverterRegistry>(new ConverterRegistry());
  parseArguments(argc, argv);
}

void SoundProcessor::parseArguments(int argc, char *argv[]) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-h" || arg == "--help") {
      helpRequested = true;
      if (argc > 2) {
        throw CmdlineException(HELP_FLAG_COMBINED_WITH_ARGUMENTS_MSG);
      }
    } else if (arg == "-c") {
      if (i + 3 >= argc) {
        throw CmdlineException(TOO_FEW_ARGUMENTS_MSG);
      }
      configFile = argv[++i];
      outputFile = argv[++i];
      while (++i < argc) {
        inputFiles.push_back(argv[i]);
      }
    } else {
      throw CmdlineException(UNKNOWN_FLAG_MSG + arg);
    }
  }
}

void SoundProcessor::showHelp() {
  std::cout << HELP_MESSAGE;
  std::cout << AVAILABLE_CONVERTERS_MSG;
  std::cout << registry->getConvertersInfo();
}

void SoundProcessor::run() {
  if (helpRequested) {
    showHelp();
    return;
  }
  if (outputFile.size() < 5 ||
      outputFile.substr(outputFile.size() - 4) != ".wav") {
    throw CmdlineException(UNEXPECTED_AUDIOFILE_FORMAT_MSG + outputFile);
  }

  for (const auto &input : inputFiles) {
    if (input.size() < 5 || input.substr(input.size() - 4) != ".wav") {
      throw CmdlineException(UNEXPECTED_AUDIOFILE_FORMAT_MSG + input);
    }
  }
  Pipeline pipeline(configFile, outputFile, inputFiles, std::move(registry));
  pipeline.process();
  std::cout << SAVED_TO_MSG << outputFile << "\n";
}