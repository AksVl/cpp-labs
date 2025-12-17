#include "sound_processor.h"
#include "exceptions.h"
#include "pipeline.h"
#include "registry.h"
#include <algorithm>
#include <iostream>

#define HELP_MESSAGE                                                           \
  "Usage:\n  sound_processor -c <config.txt> <output.wav> <input1.wav> "       \
  "[<input2.wav> ...]\n  sound_processor -h | --help\nOptions:\n  -c "         \
  "<config>    Configuration file with processing pipeline\n  <output.wav>   " \
  "Output WAV file name\n  <input*.wav>   One or more input WAV files\n  -h, " \
  "--help     Show this help message\n"

SoundProcessor::SoundProcessor(int argc, char *argv[]) {
  if (argc < 2) {
    throw CmdlineException(NO_ARGUMENTS_MSG);
  }
  parseArguments(argc, argv);
}

void SoundProcessor::parseArguments(int argc, char *argv[]) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];

    if (arg == "-h" || arg == "--help") {
      if (helpRequested) {
        throw CmdlineException("Duplicate help flag");
      }
      helpRequested = true;

      // -h should be standalone
      if (argc > 2) {
        throw CmdlineException(HELP_FLAG_COMBINED_WITH_ARGUMENTS_MSG);
      }
    } else if (arg == "-c") {
      // -c requires at least 3 more arguments: config, output, and at least one
      // input
      if (i + 3 >= argc) {
        throw CmdlineException("Insufficient arguments for -c flag");
      }

      configFile = argv[++i];
      outputFile = argv[++i];

      // Collect all remaining arguments as input files
      while (++i < argc) {
        inputFiles.push_back(argv[i]);
      }

      if (inputFiles.empty()) {
        throw CmdlineException("At least one input file is required");
      }
    } else {
      throw CmdlineException("Unknown argument: " + arg);
    }
  }
}

void SoundProcessor::showHelp() { std::cout << HELP_MESSAGE; }

void SoundProcessor::run() {
  if (helpRequested) {
    showHelp();
    return;
  }

  if (configFile.empty() || outputFile.empty() || inputFiles.empty()) {
    throw CmdlineException("Missing required arguments. Use -h for help.");
  }

  if (outputFile.size() < 5 ||
      outputFile.substr(outputFile.size() - 4) != ".wav") {
    throw CmdlineException("Output file must have .wav extension");
  }

  for (const auto &input : inputFiles) {
    if (input.size() < 5 || input.substr(input.size() - 4) != ".wav") {
      throw CmdlineException("Input file must have .wav extension: " + input);
    }
  }
  try {
    Pipeline pipeline(configFile, outputFile, inputFiles);
    pipeline.process();
    std::cout << "Processing completed successfully.\n";
    std::cout << "Output saved to: " << outputFile << "\n";
  } catch (const SoundProcessorException &e) {
    throw;
  }
}