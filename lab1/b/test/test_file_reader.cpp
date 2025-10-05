#include "../src/file_reader.h"
#include <fstream>
#include <gtest/gtest.h>

class FileReaderTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Create a test file
    std::ofstream test_file("test_input.txt");
    test_file << "Hello, World! This is a test.\n";
    test_file << "Another line with words.";
    test_file.close();
  }

  void TearDown() override {
    // Remove test file
    std::remove("test_input.txt");
  }
};

TEST_F(FileReaderTest, ReadWordsFromFile) {
  FileReader reader("test_input.txt");
  std::string word;

  std::vector<std::string> expected_words = {
      "hello", "world",   "this", "is",   "a",
      "test",  "another", "line", "with", "words"};

  for (const auto &expected : expected_words) {
    EXPECT_TRUE(reader.readNextWord(word));
    EXPECT_EQ(word, expected);
  }
  EXPECT_FALSE(reader.readNextWord(word));
}

TEST_F(FileReaderTest, InvalidFile) {
  FileReader reader("non_existent_file.txt");
  std::string word;
  EXPECT_FALSE(reader.readNextWord(word));
}