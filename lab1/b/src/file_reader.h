#ifndef OOP_CPP_FILEREADER_H
#define OOP_CPP_FILEREADER_H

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

  bool readNextWord(string &word);

  void close();
};

#endif // OOP_CPP_FILEREADER_H