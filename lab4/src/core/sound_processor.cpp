#include "sound_processor.h"
#include "exceptions.h"
#include "pipeline.h"
#include "registry.h"
#include <algorithm>
#include <iostream>

SoundProcessor::SoundProcessor(int argc, char *argv[]) {
  if (argc < 2) {
    throw CmdlineException("No arguments provided. Use -h for help.");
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
        throw CmdlineException(
            "Help flag cannot be combined with other arguments");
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

void SoundProcessor::showHelp() {
  std::cout << "Sound Processor - Audio Processing Tool\n\n";
  std::cout << "Usage:\n";
  std::cout << "  sound_processor -c <config.txt> <output.wav> <input1.wav> "
               "[<input2.wav> ...]\n";
  std::cout << "  sound_processor -h | --help\n";
  std::cout << "  sound_processor -v | --version\n\n";

  std::cout << "Options:\n";
  std::cout << "  -c <config>    Configuration file with processing pipeline\n";
  std::cout << "  <output.wav>   Output WAV file name\n";
  std::cout << "  <input*.wav>   One or more input WAV files\n";
  std::cout << "  -h, --help     Show this help message\n";
  std::cout << "  -v, --version  Show version information\n\n";

  std::cout << "Supported WAV Format:\n";
  std::cout << "  • RIFF/WAVE container\n";
  std::cout << "  • PCM audio format (AudioFormat = 1)\n";
  std::cout << "  • Mono (NumChannels = 1)\n";
  std::cout << "  • Sample rate: 44100 Hz\n";
  std::cout << "  • Bits per sample: 16 (signed, little-endian)\n\n";

  //   // Show available converters from registry
  //   ConverterRegistry registry;
  //   std::cout << "Available Converters:\n";
  //   std::cout << "  mute <start> <end>        - Mute audio between start and
  //   end "
  //                "seconds\n";
  //   std::cout << "  mix <$n> [offset]         - Mix with input file $n
  //   (1-based) "
  //                "at offset seconds\n";
  //   std::cout << "  gain <factor>            - Multiply volume by factor
  //   (e.g., "
  //                "0.5, 1.5)\n\n";

  //   std::cout << "Notes:\n";
  //   std::cout
  //       << "  • $n refers to input file number (e.g., $1 = first input
  //       file)\n";
  //   std::cout << "  • All times are in seconds (floating point allowed)\n";
  //   std::cout << "  • Output is clamped to int16 range [-32768, 32767]\n\n";

  //   std::cout << "Example:\n";
  //   std::cout
  //       << "  sound_processor -c config.txt output.wav input1.wav
  //       input2.wav\n\n";
  //   std::cout << "Config file example:\n";
  //   std::cout << "  # Mute first 30 seconds\n";
  //   std::cout << "  mute 0 30\n";
  //   std::cout << "  # Mix with second input starting at 10 seconds\n";
  //   std::cout << "  mix $2 10\n";
  //   std::cout << "  # Increase volume by 1.5x\n";
  //   std::cout << "  gain 1.5\n";
}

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