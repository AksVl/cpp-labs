#include "stats.h"
#include <algorithm>

using namespace std;

Stats::Stats() {
  totalCount = 0;
  wordsCounts.clear();
}

Stats::~Stats() { wordsCounts.clear(); }

void Stats::addWord(string word) {
  wordsCounts[word]++;
  totalCount++;
}

vector<std::tuple<string, size_t, double>> Stats::getStats() {
  vector<pair<string, size_t>> wordsCountsVector(wordsCounts.begin(),
                                                 wordsCounts.end());
  vector<tuple<string, size_t, double>> result;
  for (const auto &pair : wordsCountsVector) {
    result.push_back(
        make_tuple(pair.first, pair.second, (double)pair.second * 100.0 / totalCount));
  }
  sort(result.begin(), result.end(),
       [](const auto &a, const auto &b) { return get<1>(a) > get<1>(b); });
  return result;
}