#include "pipeline.h"
#include "config_parser.h"
#include "converter.h"
#include "registry.h"
#include <cstring>
#include <iostream>
#include <memory>

Pipeline::Pipeline(std::string configFile, std::string outputFile,
                   std::vector<std::string> inputFiles) {
  output = new WavWritter(outputFile);
  for (auto inputFile : inputFiles) {
    inputs.emplace_back(new WavReader(inputFile));
  }
  ConfigParser *configParser = new ConfigParser();
  converters = configParser->parse(configFile);
  delete configParser;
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
  if (converters.empty()) {
    if (!inputs.empty() && inputs[0]) {
      memcpy(output, inputs[0], length * sizeof(Sample));
    }
    return;
  }
  for (auto converter : converters) {
    converter->process(inputs, output, length);
    inputs[0] = output;
  }
}

void Pipeline::process() {
  Sample buffer[BUFFER_SIZE];
  std::vector<Sample *> inputsBuffers;
  size_t actualReadSize = BUFFER_SIZE;

  while (true) {
    inputsBuffers.clear();
    bool allInputsEOF = true;
    memset(buffer, 0, BUFFER_SIZE * sizeof(Sample));
    actualReadSize = BUFFER_SIZE;
    for (auto input : inputs) {
      if (!input->eof()) {
        allInputsEOF = false;
        input->readChunk();
        if (input->getPosition() > 0) {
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