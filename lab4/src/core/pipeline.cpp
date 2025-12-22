#include "pipeline.h"
#include "config_parser.h"
#include "converter.h"
#include "registry.h"
#include <cstring>
#include <iostream>
#include <memory>

Pipeline::Pipeline(std::string configFile, std::string outputFile,
                   std::vector<std::string> inputFiles,
                   std::unique_ptr<ConverterRegistry> registry) {
  input = std::unique_ptr<WavReader>(new WavReader(inputFiles[0]));
  output = std::unique_ptr<WavWriter>(new WavWriter(outputFile));
  auto configParser =
      std::unique_ptr<ConfigParser>(new ConfigParser(inputFiles));
  converters = configParser->parse(configFile, std::move(registry));
}

Pipeline::~Pipeline() {}

void Pipeline::process() {
  while (!input->eof()) {
    input->readChunk();
    Sample *buffer = input->getBuffer();
    for (auto &converter : converters) {
      converter->process(buffer, BUFFER_SIZE);
    }
    output->writeSamples(buffer, BUFFER_SIZE);
  }
  output->endWriting();
}