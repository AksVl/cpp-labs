#pragma once

#include <map>
#include <string>
#include <vector>

using std::map;
using std::string;
using std::vector;

class Stats {
private:
  map<string, size_t> wordsCounts;
  int totalCount;
public:
  Stats();
  ~Stats();
  void addWord(string word);
  vector<std::tuple<string, size_t, double>> getStats();
};
