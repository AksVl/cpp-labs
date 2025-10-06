#include <algorithm>
#include <utility>

#include "stats.h"

Stats::Stats() {
  totalCount = 0;
  wordsCounts.clear();
}

Stats::~Stats() { wordsCounts.clear(); }

void Stats::addWord(std::string word) {
  wordsCounts[word]++;
  totalCount++;
}

std::vector<std::tuple<std::string, size_t, double>> Stats::getStats() {
  std::vector<std::pair<std::string, size_t>> wordsCountsVector(wordsCounts.begin(),
                                                 wordsCounts.end());
  std::vector<std::tuple<std::string, size_t, double>> result;
  for (const auto &pair : wordsCountsVector) {
    result.push_back(
        std::make_tuple(pair.first, pair.second, (double)pair.second * 100.0 / totalCount));
  }
  std::sort(result.begin(), result.end(),
       [](const auto &a, const auto &b) { return std::get<1>(a) > std::get<1>(b); });
  return result;
}