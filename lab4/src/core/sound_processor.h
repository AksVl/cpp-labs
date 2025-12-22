#pragma once

#include "exceptions.h"
#include "registry.h"
#include <memory>
#include <string>
#include <vector>

class SoundProcessor {
public:
  SoundProcessor(int argc, char *argv[]);
  ~SoundProcessor(){};

  void run();

private:
  void parseArguments(int argc, char *argv[]);
  void showHelp();
  void validateArguments();

  std::string configFile;
  std::string outputFile;
  std::vector<std::string> inputFiles;
  std::unique_ptr<ConverterRegistry> registry;
  bool helpRequested = false;
};