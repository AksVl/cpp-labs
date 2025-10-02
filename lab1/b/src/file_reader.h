#pragma once

#include "list"
#include "string"
#include <fstream>

using std::ifstream;
using std::list;
using std::string;

class FileReader {
private:
  string filename;
  ifstream *file;
  list<string> lineBuffer;

  bool readNextLine();

public:
  FileReader(string filename);
  ~FileReader();
  bool readNextWord(string &word);
  void close();
};