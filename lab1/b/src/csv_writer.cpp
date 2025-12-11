#include <format>

#include "csv_writer.h"

CSVWritter::CSVWritter(std::string filename) {
  this->filename = filename;
  this->file.open(filename);
}

CSVWritter::~CSVWritter() { file.close(); }

void CSVWritter::writeWord(std::string word) {
  if (isWordFirst) {
    file << word;
    isWordFirst = false;
  } else {
    file << ", " << word;
  }
}

void CSVWritter::writeWord(size_t number) {
  this->writeWord(std::to_string(number));
}

void CSVWritter::writeWord(int number) {
  this->writeWord(std::to_string(number));
}

void CSVWritter::setDoublePrecision(int precision) {
  this->doublePrecision = precision;
}

void CSVWritter::writeWord(double number) {
  this->writeWord(std::format("{:.{}f}", number, this->doublePrecision));
}

void CSVWritter::endLine() {
  file << std::endl;
  isWordFirst = true;
}