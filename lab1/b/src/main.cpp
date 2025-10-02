#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <format>
#include <tuple>

#include "file_reader.h"
#include "stats.h"
#include "csv_writer.h"

int main(int argc, char *argv[]) {
  FileReader fileReader(argv[1]);
  std::string word;
  Stats stats;
  while (fileReader.readNextWord(word)) {
    stats.addWord(word);
  }
  vector<std::tuple<string, size_t, double>> outputStrings = stats.getStats();
  CSVWritter csvWriter(argv[2]);
  csvWriter.writeWord("word");
  csvWriter.writeWord("count");
  csvWriter.writeWord("percent");
  csvWriter.endLine();
  csvWriter.setDoublePrecision(5);
  for (const auto &tuple : outputStrings) {
    csvWriter.writeWord(std::get<0>(tuple));
    csvWriter.writeInt(std::get<1>(tuple));
    csvWriter.writeDouble(std::get<2>(tuple));
    csvWriter.endLine();
  }
  return 0;
}
