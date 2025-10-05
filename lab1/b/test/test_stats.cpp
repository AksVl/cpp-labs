#include "../src/stats.h"
#include <gtest/gtest.h>

TEST(StatsTest, AddWordIncrementsCount) {
  Stats stats;
  stats.addWord("hello");
  stats.addWord("hello");
  stats.addWord("world");

  auto result = stats.getStats();

  // Should have 2 unique words
  ASSERT_EQ(result.size(), 2);

  // Check counts
  EXPECT_EQ(std::get<1>(result[0]), 2); // "hello" should be first with count 2
  EXPECT_EQ(std::get<1>(result[1]), 1); // "world" should be second with count 1

  // Check percentages
  EXPECT_NEAR(std::get<2>(result[0]), 66.666, 0.1); // 2/3 ≈ 66.666%
  EXPECT_NEAR(std::get<2>(result[1]), 33.333, 0.1); // 1/3 ≈ 33.333%
}

TEST(StatsTest, EmptyStats) {
  Stats stats;
  auto result = stats.getStats();
  EXPECT_TRUE(result.empty());
}

TEST(StatsTest, SortingOrder) {
  Stats stats;
  stats.addWord("c");
  stats.addWord("b");
  stats.addWord("b");
  stats.addWord("a");
  stats.addWord("a");
  stats.addWord("a");

  auto result = stats.getStats();

  // Should be sorted by count descending
  EXPECT_EQ(std::get<0>(result[0]), "a");
  EXPECT_EQ(std::get<1>(result[0]), 3);

  EXPECT_EQ(std::get<0>(result[1]), "b");
  EXPECT_EQ(std::get<1>(result[1]), 2);

  EXPECT_EQ(std::get<0>(result[2]), "c");
  EXPECT_EQ(std::get<1>(result[2]), 1);
}