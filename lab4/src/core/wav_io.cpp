#include "wav_io.h"
#include "exceptions.h"
#include <cstring>

#define UNABLE_TO_OPEN_MSG "cannot open "
#define UNABLE_TO_READ_HEADER_MSG "cannot read header "
#define UNSUPPORTED_FORMAT_HEADER_MSG                                          \
  "file's header does not match expected format header "
#define OUT_OF_RANGE_SAMPLE_MSG "cannot move to a sample that is out of range "

WavReader::WavReader(const std::string &filename) {
  file = fopen(filename.c_str(), "rb");
  if (file == nullptr) {
    throw IoException(UNABLE_TO_OPEN_MSG + filename);
  }
  readHeader();
  checkFormat();
  length = header.subchunk2Size / sizeof(Sample);
  moveToSample(0);
  buffer = new Sample[BUFFER_SIZE];
  memset(buffer, 0, BUFFER_SIZE * sizeof(Sample));
}

WavReader::~WavReader() {
  delete[] buffer;
  fclose(file);
}

void WavReader::readHeader() {
  fseek(file, 0, SEEK_SET);

  // Read RIFF header
  char riff[4];
  if (fread(riff, 1, 4, file) != 4) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
  if (memcmp(riff, "RIFF", 4) != 0) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }

  // Read chunk size
  if (fread(&header.chunkSize, 4, 1, file) != 1) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }

  // Read format
  char wave[4];
  if (fread(wave, 1, 4, file) != 4) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
  if (memcmp(wave, "WAVE", 4) != 0) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }

  // Now find fmt and data chunks (they might not be in order)
  bool fmtFound = false, dataFound = false;

  while (!fmtFound || !dataFound) {
    char chunkId[4];
    uint32_t chunkSize;

    // Read chunk ID
    if (fread(chunkId, 1, 4, file) != 4) {
      throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
    }

    // Read chunk size
    if (fread(&chunkSize, 4, 1, file) != 1) {
      throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
    }

    // Check which chunk this is
    if (memcmp(chunkId, "fmt ", 4) == 0) {
      fmtFound = true;

      // Read fmt chunk data
      fread(&header.audioFormat, 2, 1, file);
      fread(&header.numChannels, 2, 1, file);
      fread(&header.sampleRate, 4, 1, file);
      fread(&header.byteRate, 4, 1, file);
      fread(&header.blockAlign, 2, 1, file);
      fread(&header.bitsPerSample, 2, 1, file);

      // Skip any extra bytes in fmt chunk (if subchunk1Size > 16)
      if (chunkSize > 16) {
        fseek(file, chunkSize - 16, SEEK_CUR);
      }
    } else if (memcmp(chunkId, "data", 4) == 0) {
      dataFound = true;
      header.subchunk2Size = chunkSize;
      dataStartPos = ftell(file);
      length = chunkSize / sizeof(Sample);

      // Don't skip - this is where the audio data starts
      break;
    } else {
      // Skip other chunks (like LIST, INFO, JUNK, etc.)
      fseek(file, chunkSize, SEEK_CUR);
    }
  }

  if (!fmtFound || !dataFound) {
    throw UnsupportedFormatException(UNSUPPORTED_FORMAT_HEADER_MSG);
  }
}

void WavReader::checkFormat() {
  // Check format requirements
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

  // Clear the buffer
  memset(buffer, 0, BUFFER_SIZE * sizeof(Sample));

  int64_t leftInFile = length - position;
  size_t samplesToRead = static_cast<size_t>(
      std::min(leftInFile, static_cast<int64_t>(BUFFER_SIZE)));

  if (samplesToRead == 0) {
    bufferSize = 0;
    return;
  }

  size_t samplesRead = fread(buffer, sizeof(Sample), samplesToRead, file);
  position += samplesRead;
  bufferSize = samplesRead;

  // Clear any unused portion of buffer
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
  fseek(file, bytePosition, SEEK_SET);
  position = sample;
}

WavWritter::WavWritter(const std::string &filename) {
  file = fopen(filename.c_str(), "wb");
  if (!file) {
    throw IoException(UNABLE_TO_OPEN_MSG + filename);
  }
  // Don't write header yet - we'll write it at the end with correct size
  // But we need to write a placeholder to reserve space
  writeHeader(0);
}

WavWritter::~WavWritter() {
  if (file) {
    endWriting();
    fclose(file);
  }
}

void WavWritter::writeHeader(int64_t length) {
  if (!file)
    return;

  // Save current position
  long currentPos = ftell(file);

  // Create and fill the header
  WavHeader header;
  memcpy(header.chunkId, "RIFF", 4);
  memcpy(header.format, "WAVE", 4);
  memcpy(header.subchunk1Id, "fmt ", 4);
  header.subchunk1Size = 16;
  header.audioFormat = 1;
  header.numChannels = 1;
  header.sampleRate = 44100;
  header.byteRate =
      88200; // sampleRate * numChannels * bitsPerSample/8 = 44100 * 1 * 2
  header.blockAlign = 2; // numChannels * bitsPerSample/8 = 1 * 2
  header.bitsPerSample = 16;
  memcpy(header.subchunk2Id, "data", 4);

  // Calculate sizes correctly
  uint32_t dataSize = static_cast<uint32_t>(length * sizeof(Sample));
  header.subchunk2Size = dataSize;
  header.chunkSize = dataSize + 36; // dataSize + 44 - 8 = dataSize + 36

  // Write header at the beginning
  fseek(file, 0, SEEK_SET);
  fwrite(&header, sizeof(WavHeader), 1, file);

  // Restore position if we're not at the end of writing
  if (currentPos != -1) {
    fseek(file, currentPos, SEEK_SET);
  }
}

void WavWritter::writeSamples(Sample *buffer, size_t bufferLength) {
  if (!file) {
    return;
  }
  fwrite(buffer, sizeof(Sample), bufferLength, file);
  samplesWritten += bufferLength;
}

void WavWritter::endWriting() {
  if (!file) {
    return;
  }

  // Write final header with correct length
  writeHeader(samplesWritten);
}