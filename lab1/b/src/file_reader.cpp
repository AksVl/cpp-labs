#include "file_reader.h"
#include <cctype>

FileReader::FileReader(std::string filename) {
  this->filename = filename;
  this->file = new std::ifstream(filename);
}

bool FileReader::readNextLine() {
  if (!file->is_open()) {
    return false;
  }
  lineBuffer.clear();
  if (file->eof()) {
    return false;
  }
  std::string line;
  std::getline(*file, line);
  std::list<std::string> words;
  std::string word;
  for (char ch : line) {
    if (std::isalnum(ch)) {
      word += std::tolower(ch);
    } else if (!word.empty()) {
      words.push_back(word);
      word.clear();
    }
  }
  if (!word.empty()) {
    words.push_back(word);
  }
  FileReader::lineBuffer = words;
  return true;
}

bool FileReader::readNextWord(std::string &word) {
  if (lineBuffer.empty() && FileReader::readNextLine() == false) {
    return false;
  }
  if (lineBuffer.empty()) {
    if (FileReader::readNextLine() == false) {
      return false;
    }
  }
  word = lineBuffer.front();
  lineBuffer.pop_front();
  return true;
}

FileReader::~FileReader() {
  if (file) {
    file->close();
    delete file;
    file = nullptr;
  }
  if (lineBuffer.size() > 0) {
    lineBuffer.clear();
  }
}
