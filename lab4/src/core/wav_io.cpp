#include "wav_io.h"
#include "exceptions.h"
#include <cstring>

WavReader::WavReader(const std::string &filename)
    : file(filename, std::ios::binary) {
  if (!file.is_open()) {
    throw IoException(UNABLE_TO_OPEN_MSG + filename);
  }
  readHeader();
  checkFormat();
  length = header.subchunk2Size / sizeof(Sample);
  moveToSample(0);
  buffer = new Sample[BUFFER_SIZE];
  memset(buffer, 0, BUFFER_SIZE * sizeof(Sample));
}

WavReader::~WavReader() { delete[] buffer; }

void WavReader::readHeader() {
  file.seekg(0, std::ios::beg);

  char riff[4];
  if (!file.read(riff, 4)) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
  if (memcmp(riff, "RIFF", 4) != 0) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }

  if (!file.read(reinterpret_cast<char *>(&header.chunkSize),
                 sizeof(header.chunkSize))) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }

  char wave[4];
  if (!file.read(wave, 4)) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
  if (memcmp(wave, "WAVE", 4) != 0) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }

  bool fmtFound = false, dataFound = false;
  while (!fmtFound || !dataFound) {
    char chunkId[4];
    uint32_t chunkSize;

    if (!file.read(chunkId, 4)) {
      throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
    }
    if (!file.read(reinterpret_cast<char *>(&chunkSize), sizeof(chunkSize))) {
      throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
    }

    if (memcmp(chunkId, "fmt ", 4) == 0) {
      fmtFound = true;
      file.read(reinterpret_cast<char *>(&header.audioFormat),
                sizeof(header.audioFormat));
      file.read(reinterpret_cast<char *>(&header.numChannels),
                sizeof(header.numChannels));
      file.read(reinterpret_cast<char *>(&header.sampleRate),
                sizeof(header.sampleRate));
      file.read(reinterpret_cast<char *>(&header.byteRate),
                sizeof(header.byteRate));
      file.read(reinterpret_cast<char *>(&header.blockAlign),
                sizeof(header.blockAlign));
      file.read(reinterpret_cast<char *>(&header.bitsPerSample),
                sizeof(header.bitsPerSample));

      if (chunkSize > 16) {
        file.seekg(chunkSize - 16, std::ios::cur);
      }
    } else if (memcmp(chunkId, "data", 4) == 0) {
      dataFound = true;
      header.subchunk2Size = chunkSize;
      dataStartPos = file.tellg();
      length = chunkSize / sizeof(Sample);
      break;
    } else {
      file.seekg(chunkSize, std::ios::cur);
    }
  }

  if (!fmtFound || !dataFound) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
}

void WavReader::checkFormat() {
  if (header.audioFormat != 1 || header.numChannels != 1 ||
      header.sampleRate != 44100 || header.bitsPerSample != 16) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
}

void WavReader::readChunk() {
  if (eof()) {
    bufferSize = 0;
    return;
  }

  memset(buffer, 0, BUFFER_SIZE * sizeof(Sample));
  int64_t leftInFile = length - position;
  size_t samplesToRead = static_cast<size_t>(
      std::min(leftInFile, static_cast<int64_t>(BUFFER_SIZE)));

  if (samplesToRead == 0) {
    bufferSize = 0;
    return;
  }

  file.read(reinterpret_cast<char *>(buffer), samplesToRead * sizeof(Sample));
  size_t samplesRead = file.gcount() / sizeof(Sample);
  position += samplesRead;
  bufferSize = samplesRead;

  if (samplesRead < BUFFER_SIZE) {
    memset(buffer + samplesRead, 0,
           (BUFFER_SIZE - samplesRead) * sizeof(Sample));
  }
}

void WavReader::moveToSample(int64_t sample) {
  if (sample < 0 || sample > length) {
    throw ProcessingException(OUT_OF_RANGE_SAMPLE_MSG);
  }
  int64_t bytePosition = dataStartPos + sample * sizeof(Sample);
  file.seekg(bytePosition);
  position = sample;
}

WavWriter::WavWriter(const std::string &filename)
    : file(filename, std::ios::binary) {
  if (!file.is_open()) {
    throw IoException(UNABLE_TO_OPEN_MSG + filename);
  }
  writeHeader(0);
}

WavWriter::~WavWriter() {
  if (file.is_open()) {
    endWriting();
  }
}

void WavWriter::writeHeader(int64_t length) {
  if (!file.is_open())
    return;

  std::streampos currentPos = file.tellp();
  WavHeader header;
  memcpy(header.chunkId, "RIFF", 4);
  memcpy(header.format, "WAVE", 4);
  memcpy(header.subchunk1Id, "fmt ", 4);
  header.subchunk1Size = 16;
  header.audioFormat = 1;
  header.numChannels = 1;
  header.sampleRate = 44100;
  header.byteRate = 88200;
  header.blockAlign = 2;
  header.bitsPerSample = 16;
  memcpy(header.subchunk2Id, "data", 4);
  uint32_t dataSize = static_cast<uint32_t>(length * sizeof(Sample));
  header.subchunk2Size = dataSize;
  header.chunkSize = dataSize + 36;

  file.seekp(0, std::ios::beg);
  file.write(reinterpret_cast<const char *>(&header), sizeof(WavHeader));

  if (currentPos != -1) {
    file.seekp(currentPos);
  }
}

void WavWriter::writeSamples(Sample *buffer, size_t bufferLength) {
  if (!file.is_open()) {
    return;
  }
  file.write(reinterpret_cast<const char *>(buffer),
             bufferLength * sizeof(Sample));
  samplesWritten += bufferLength;
}

void WavWriter::endWriting() {
  if (!file.is_open()) {
    return;
  }
  writeHeader(samplesWritten);
}