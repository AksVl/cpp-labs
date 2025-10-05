#include "../src/csv_writer.h"
#include <fstream>
#include <gtest/gtest.h>
#include <sstream>

class CSVWriterTest : public ::testing::Test {
protected:
  void TearDown() override {
    // Clean up test files
    std::remove("test_output.csv");
  }
};

TEST_F(CSVWriterTest, WriteBasicData) {
  CSVWritter writer("test_output.csv");

  writer.writeWord("Header1");
  writer.writeWord("Header2");
  writer.writeWord("Header3");
  writer.endLine();

  writer.writeWord("Data1");
  writer.writeInt(42);
  writer.setDoublePrecision(2);
  writer.writeDouble(3.14159);
  writer.endLine();

  writer.~CSVWritter(); // Force flush and close

  // Verify file content
  std::ifstream file("test_output.csv");
  std::stringstream buffer;
  buffer << file.rdbuf();
  std::string content = buffer.str();

  EXPECT_EQ(content, "Header1, Header2, Header3\nData1, 42, 3.14\n");
}

TEST_F(CSVWriterTest, DoublePrecision) {
  CSVWritter writer("test_output.csv");

  writer.setDoublePrecision(5);
  writer.writeDouble(1.23456789);
  writer.endLine();

  writer.setDoublePrecision(1);
  writer.writeDouble(9.87654321);
  writer.endLine();

  writer.~CSVWritter();

  std::ifstream file("test_output.csv");
  std::stringstream buffer;
  buffer << file.rdbuf();
  std::string content = buffer.str();

  EXPECT_EQ(content, "1.23457\n9.9\n");
}

TEST_F(CSVWriterTest, MultipleLines) {
  CSVWritter writer("test_output.csv");

  writer.writeWord("A");
  writer.writeWord("B");
  writer.endLine();

  writer.writeWord("X");
  writer.writeWord("Y");
  writer.endLine();

  writer.~CSVWritter();

  std::ifstream file("test_output.csv");
  std::stringstream buffer;
  buffer << file.rdbuf();
  std::string content = buffer.str();

  EXPECT_EQ(content, "A, B\nX, Y\n");
}