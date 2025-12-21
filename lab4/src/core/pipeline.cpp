#include "pipeline.h"
#include "config_parser.h"
#include "converter.h"
#include "registry.h"
#include <cstring>
#include <iostream>
#include <memory>

Pipeline::Pipeline(std::string configFile, std::string outputFile,
                   std::vector<std::string> inputFiles,
                   ConverterRegistry *registry) {
  input = new WavReader(inputFiles[0]);
  output = new WavWritter(outputFile);
  ConfigParser *configParser = new ConfigParser(inputFiles);
  converters = configParser->parse(configFile, registry);
  delete configParser;
}

Pipeline::~Pipeline() {
  for (auto converter : converters) {
    delete converter;
  }
  delete input;
  delete output;
}

void Pipeline::process() {
  while (!input->eof()) {
    input->readChunk();
    Sample *buffer = input->getBuffer();
    for (auto converter : converters) {
      converter->process(buffer, BUFFER_SIZE);
    }
    output->writeSamples(buffer, BUFFER_SIZE);
  }
  output->endWriting();
}
