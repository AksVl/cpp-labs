#include "pipeline.h"
#include "config_parser.h"
#include "converter.h"
#include "registry.h"
#include <cstring>
#include <iostream>
#include <memory>

Pipeline::Pipeline(std::string configFile, std::string outputFile,
                   std::vector<std::string> inputFiles) {
  ConfigParser *configParser = new ConfigParser();
  ConverterRegistry *registry = new ConverterRegistry();
  output = new WavWritter(outputFile);

  for (auto inputFile : inputFiles) {
    inputs.emplace_back(new WavReader(inputFile));
  }

  std::vector<ConfigLine *> config = configParser->parse(configFile);

  for (ConfigLine *line : config) {
    converters.emplace_back(registry->createConverter(*line));
  }

  delete configParser;
  delete registry;
  for (ConfigLine *line : config) {
    delete line;
  }
}

Pipeline::~Pipeline() {
  for (auto input : inputs) {
    delete input;
  }
  for (auto converter : converters) {
    delete converter;
  }
  delete output;
}

void Pipeline::processChunk(std::vector<Sample *> inputs, Sample *output,
                            size_t length) {
  // If no converters, just copy first input to output
  if (converters.empty()) {
    if (!inputs.empty() && inputs[0]) {
      memcpy(output, inputs[0], length * sizeof(Sample));
    }
    return;
  }

  // Process through converters
  for (auto converter : converters) {
    converter->process(inputs, output, length);
    inputs[0] = output;
  }
}

void Pipeline::process() {
  Sample buffer[BUFFER_SIZE];
  std::vector<Sample *> inputsBuffers;

  // Track the actual number of samples read
  size_t actualReadSize = BUFFER_SIZE;

  while (true) {
    inputsBuffers.clear();
    bool allInputsEOF = true;

    // Clear output buffer
    memset(buffer, 0, BUFFER_SIZE * sizeof(Sample));

    actualReadSize = BUFFER_SIZE;

    for (auto input : inputs) {
      if (!input->eof()) {
        allInputsEOF = false;
        input->readChunk();
        // Track the smallest buffer size among inputs
        if (input->getPosition() > 0) {
          // This tracks how many samples were actually read
          // We need to know this for the last chunk
        }
      }
      inputsBuffers.push_back(input->getBuffer());
    }

    if (allInputsEOF) {
      break;
    }

    processChunk(inputsBuffers, buffer, BUFFER_SIZE);
    output->writeSamples(buffer, BUFFER_SIZE);
  }

  output->endWriting();
}