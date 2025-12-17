#pragma once
#include <cstdint>
#include <string>

#define BUFFER_SIZE 4096

using Sample = int16_t;

#pragma pack(push, 1)
struct WavHeader {
  //this should be in constants
    char chunkId[4] = {'R', 'I', 'F', 'F'};
    uint32_t chunkSize;
    char format[4] = {'W', 'A', 'V', 'E'};
    char subchunk1Id[4] = {'f', 'm', 't', ' '};
    uint32_t subchunk1Size = 16;
    uint16_t audioFormat = 1;
    uint16_t numChannels = 1;
    uint32_t sampleRate = 44100;
    uint32_t byteRate = 88200;
    uint16_t blockAlign = 2;
    uint16_t bitsPerSample = 16;
    char subchunk2Id[4] = {'d', 'a', 't', 'a'};
    uint32_t subchunk2Size;
};
#pragma pack(pop)

class WavReader {
public:
  WavReader(const std::string &filename);
  ~WavReader();

  void readChunk();
  int64_t getPosition() { return position; }
  int64_t getLength() { return length; }
  Sample *getBuffer() { return buffer; }
  bool eof() { return position >= length; }
  void moveToSample(int64_t sample);

private:
  FILE *file = nullptr;
  WavHeader header;
  Sample *buffer;
  size_t bufferSize = 0;
  int64_t position = 0;
  int64_t dataStartPos;
  int64_t length = 0;

  void checkFormat();
  void readHeader();
};

class WavWritter {
public:
  WavWritter(const std::string &filename);
  ~WavWritter();

  void writeHeader(int64_t length);
  void writeSamples(Sample *buffer, size_t bufferLength);
  void endWriting();
  
  // For debugging
  int64_t getSamplesWritten() const { return samplesWritten; }

private:
  FILE *file = nullptr;
  int64_t samplesWritten = 0;
};