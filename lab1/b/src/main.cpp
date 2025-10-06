#include <string>
#include <tuple>
#include <vector>

#include "csv_writer.h"
#include "file_reader.h"
#include "stats.h"

int main(int argc, char *argv[]) {
  FileReader fileReader(argv[1]);
  std::string word;
  Stats stats;
  while (fileReader.readNextWord(word)) {
    stats.addWord(word);
  }
  std::vector<std::tuple<std::string, size_t, double>> outputStrings =
      stats.getStats();
  CSVWritter csvWriter(argv[2]);
  csvWriter.writeWord("word");
  csvWriter.writeWord("count");
  csvWriter.writeWord("percent");
  csvWriter.endLine();
  csvWriter.setDoublePrecision(5);
  for (const auto &tuple : outputStrings) {
    csvWriter.writeWord(std::get<0>(tuple));
    csvWriter.writeWord(std::get<1>(tuple));
    csvWriter.writeWord(std::get<2>(tuple));
    csvWriter.endLine();
  }
  return 0;
}