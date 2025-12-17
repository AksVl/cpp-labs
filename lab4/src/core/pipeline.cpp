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

void Pipeline::process() {
  while (true) {
    // bool allInputsEof = true;
    // for (auto input : inputs) {
    //   if (!input->eof()) {
    //     allInputsEof = false;
    //   }
    // }
    if (inputs[0]->eof()) {
      break;
    }
    inputs[0]->readChunk();
    Sample *buffer = inputs[0]->getBuffer();
    for (auto converter : converters) {
      converter->process(buffer, inputs, BUFFER_SIZE);
    }
    output->writeSamples(buffer, BUFFER_SIZE);
  }
  output->endWriting();
}
