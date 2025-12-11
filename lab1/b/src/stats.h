#pragma once

#include <map>
#include <string>
#include <tuple>
#include <vector>

class Stats {
private:
  std::map<std::string, size_t> wordsCounts;
  int totalCount;

public:
  Stats();
  ~Stats();
  void addWord(std::string word);
  std::vector<std::tuple<std::string, size_t, double>> getStats();
};