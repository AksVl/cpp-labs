#pragma once

#include <fstream>
#include <list>
#include <string>

class FileReader {
private:
  std::string filename;
  std::ifstream *file;
  std::list<std::string> lineBuffer;

  bool readNextLine();

public:
  FileReader(std::string filename);
  ~FileReader();
  bool readNextWord(std::string &word);
  void close();
};
