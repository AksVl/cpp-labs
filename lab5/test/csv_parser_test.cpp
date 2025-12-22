#include "csv_parser.h"
#include "exceptions.h"
#include "improved_csv_parser.h"
#include "tuple_output.h"
#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

// tuple output
TEST(TupleOutputTest, EmptyTuple) {
  std::tuple<> empty;
  std::stringstream ss;
  ss << empty;
  EXPECT_EQ(ss.str(), "()");
}

TEST(TupleOutputTest, SingleElement) {
  std::tuple<int> t1{42};
  std::stringstream ss1;
  ss1 << t1;
  EXPECT_EQ(ss1.str(), "(42)");

  std::tuple<std::string> t2{"hello"};
  std::stringstream ss2;
  ss2 << t2;
  EXPECT_EQ(ss2.str(), "(hello)");
}

TEST(TupleOutputTest, MultipleElements) {
  std::tuple<int, double, std::string> t{1, 3.14, "test"};
  std::stringstream ss;
  ss << t;
  EXPECT_EQ(ss.str(), "(1, 3.14, test)");
}

TEST(TupleOutputTest, StringsWithSpecialChars) {
  std::tuple<std::string, std::string> t{"a,b", "c\"d"};
  std::stringstream ss;
  ss << t;
  EXPECT_EQ(ss.str(), "(a,b, c\"d)");
}

// csv parser
TEST(CsvParserTest, CorrectParsing) {
  std::stringstream ss("1,test,3.14\n2,world,2.71");
  CsvParser<int, std::string, double> parser(ss);

  std::tuple<int, std::string, double> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 1);
  EXPECT_EQ(std::get<1>(row), "test");
  EXPECT_DOUBLE_EQ(std::get<2>(row), 3.14);

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 2);
  EXPECT_EQ(std::get<1>(row), "world");
  EXPECT_DOUBLE_EQ(std::get<2>(row), 2.71);

  EXPECT_FALSE(parser.parseNextLine(row));
}

TEST(CsvParserTest, IteratorUsage) {
  std::stringstream ss("1,test\n2,world\n3,foo");
  CsvParser<int, std::string> parser(ss);

  std::vector<std::tuple<int, std::string>> results;
  for (const auto &row : parser) {
    results.push_back(row);
  }

  ASSERT_EQ(results.size(), 3);
  EXPECT_EQ(std::get<0>(results[0]), 1);
  EXPECT_EQ(std::get<1>(results[0]), "test");
  EXPECT_EQ(std::get<0>(results[2]), 3);
  EXPECT_EQ(std::get<1>(results[2]), "foo");
}

TEST(CsvParserTest, SkipRows) {
  std::stringstream ss("header1,header2\nignore1,ignore2\n1,test\n2,world");
  CsvParser<int, std::string> parser(ss, 2);

  std::tuple<int, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 1);
  EXPECT_EQ(std::get<1>(row), "test");

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 2);
  EXPECT_EQ(std::get<1>(row), "world");

  EXPECT_FALSE(parser.parseNextLine(row));
}

TEST(CsvParserTest, TooFewColumns) {
  std::stringstream ss("1,test");
  CsvParser<int, std::string, double> parser(ss);

  std::tuple<int, std::string, double> row;
  EXPECT_THROW(parser.parseNextLine(row), CsvParserException);
}

TEST(CsvParserTest, TooManyColumns) {
  std::stringstream ss("1,test,3.14,extra");
  CsvParser<int, std::string> parser(ss);

  std::tuple<int, std::string> row;
  EXPECT_THROW(parser.parseNextLine(row), CsvParserException);
}

TEST(CsvParserTest, TypeConversionError) {
  std::stringstream ss("not_a_number,test");
  CsvParser<int, std::string> parser(ss);

  std::tuple<int, std::string> row;
  EXPECT_THROW(parser.parseNextLine(row), CsvParserException);
}

TEST(CsvParserTest, LineNumberInError) {
  std::stringstream ss("1,test\n2,3,extra");
  CsvParser<int, std::string> parser(ss);

  std::tuple<int, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));

  try {
    parser.parseNextLine(row);
    FAIL() << "Expected CsvParserException";
  } catch (const CsvParserException &e) {
    std::string error = e.what();
    EXPECT_TRUE(error.find("line 2") != std::string::npos);
  }
}

// improved csv parser
TEST(ImprovedCsvParserTest, QuotesHandling) {
  std::stringstream ss("\"value,with,commas\",\"value with \"\"quotes\"\"\"");
  ImprovedCsvParser<std::string, std::string> parser(ss);

  std::tuple<std::string, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "value,with,commas");
  EXPECT_EQ(std::get<1>(row), "value with \"quotes\"");
}

TEST(ImprovedCsvParserTest, DoubledQuotes) {
  std::stringstream ss("\"Test \"\"quoted\"\" string\"");
  ImprovedCsvParser<std::string> parser(ss);

  std::tuple<std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "Test \"quoted\" string");
}

TEST(ImprovedCsvParserTest, CustomDelimiters) {
  std::stringstream ss("1|test|3.14\n2|world|2.71");
  ImprovedCsvParser<int, std::string, double> parser(ss, 0, '\n', '|');

  std::tuple<int, std::string, double> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 1);
  EXPECT_EQ(std::get<1>(row), "test");
  EXPECT_DOUBLE_EQ(std::get<2>(row), 3.14);

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 2);
  EXPECT_EQ(std::get<1>(row), "world");
  EXPECT_DOUBLE_EQ(std::get<2>(row), 2.71);
}

TEST(ImprovedCsvParserTest, CustomQuoteChar) {
  std::stringstream ss("'value,with,commas','value with ''quotes'''");
  ImprovedCsvParser<std::string, std::string> parser(ss, 0, '\n', ',', '\'');

  std::tuple<std::string, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "value,with,commas");
  EXPECT_EQ(std::get<1>(row), "value with 'quotes'");
}

TEST(ImprovedCsvParserTest, EmptyFields) {
  std::stringstream ss(",test,,\n1,,3.14,");
  ImprovedCsvParser<std::string, std::string, std::string, std::string> parser(
      ss);

  std::tuple<std::string, std::string, std::string, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "");
  EXPECT_EQ(std::get<1>(row), "test");
  EXPECT_EQ(std::get<2>(row), "");
  EXPECT_EQ(std::get<3>(row), "");

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "1");
  EXPECT_EQ(std::get<1>(row), "");
  EXPECT_EQ(std::get<2>(row), "3.14");
  EXPECT_EQ(std::get<3>(row), "");
}

TEST(ImprovedCsvParserTest, UnclosedQuote) {
  std::stringstream ss("\"unclosed quote");
  ImprovedCsvParser<std::string> parser(ss);

  std::tuple<std::string> row;
  EXPECT_THROW(parser.parseNextLine(row), CsvParserException);
}

TEST(ImprovedCsvParserTest, UnexpectedQuote) {
  std::stringstream ss("value\"with quote");
  ImprovedCsvParser<std::string> parser(ss);

  std::tuple<std::string> row;
  EXPECT_THROW(parser.parseNextLine(row), CsvParserException);
}

TEST(ImprovedCsvParserTest, LineAndColumnInError) {
  std::stringstream ss("1,2\n2,not_a_number");
  ImprovedCsvParser<int, int> parser(ss);

  std::tuple<int, int> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 1);
  EXPECT_EQ(std::get<1>(row), 2);

  try {
    parser.parseNextLine(row);
    FAIL() << "Expected CsvParserException";
  } catch (const CsvParserException &e) {
    std::string error = e.what();
    EXPECT_TRUE(error.find("line 2") != std::string::npos);
    EXPECT_TRUE(error.find("column 2") != std::string::npos);
    EXPECT_TRUE(error.find("Cannot convert") != std::string::npos);
  }
}

TEST(ImprovedCsvParserTest, ColumnErrorInMiddleOfRow) {
  std::stringstream ss("1,2,3\n4,invalid_number,6");
  ImprovedCsvParser<int, int, int> parser(ss);

  std::tuple<int, int, int> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 1);
  EXPECT_EQ(std::get<1>(row), 2);
  EXPECT_EQ(std::get<2>(row), 3);

  try {
    parser.parseNextLine(row);
    FAIL() << "Expected CsvParserException";
  } catch (const CsvParserException &e) {
    std::string error = e.what();
    EXPECT_TRUE(error.find("line 2") != std::string::npos);
    EXPECT_TRUE(error.find("column 2") != std::string::npos);
  }
}

TEST(ImprovedCsvParserTest, MixedTests) {
  std::stringstream ss("1,3.14,1,text");
  ImprovedCsvParser<int, double, bool, std::string> parser(ss);

  std::tuple<int, double, bool, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), 1);
  EXPECT_DOUBLE_EQ(std::get<1>(row), 3.14);
  EXPECT_EQ(std::get<2>(row), true);
  EXPECT_EQ(std::get<3>(row), "text");
}

TEST(ImprovedCsvParserTest, BoolTypes) {
  std::stringstream ss("true,false\nTRUE,FALSE\n1,0");
  ImprovedCsvParser<bool, bool> parser(ss);

  std::tuple<bool, bool> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), true);
  EXPECT_EQ(std::get<1>(row), false);

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), true);
  EXPECT_EQ(std::get<1>(row), false);

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), true);
  EXPECT_EQ(std::get<1>(row), false);
}

TEST(ImprovedCsvParserTest, MultipleLinesWithQuotes) {
  std::stringstream ss("\"line\none\",1\n\"line\ntwo\",2");
  ImprovedCsvParser<std::string, int> parser(ss, 0, '\n', ',');

  std::tuple<std::string, int> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "line\none");
  EXPECT_EQ(std::get<1>(row), 1);

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "line\ntwo");
  EXPECT_EQ(std::get<1>(row), 2);
}

TEST(ImprovedCsvParserTest, EmptyStream) {
  std::stringstream ss("");
  ImprovedCsvParser<int> parser(ss);

  std::tuple<int> row;
  EXPECT_FALSE(parser.parseNextLine(row));
  EXPECT_FALSE(parser.parseNextLine(row));
}

TEST(ImprovedCsvParserTest, OnlyEmptyLines) {
  std::stringstream ss("\n\n\n");
  ImprovedCsvParser<int, std::string> parser(ss);

  std::tuple<int, std::string> row;
  EXPECT_FALSE(parser.parseNextLine(row));
  EXPECT_FALSE(parser.parseNextLine(row));
  EXPECT_FALSE(parser.parseNextLine(row));
}

TEST(ImprovedCsvParserTest, TrailingDelimiter) {
  std::stringstream ss("field1,field2,\nvalue1,value2,");
  ImprovedCsvParser<std::string, std::string, std::string> parser(ss);

  std::tuple<std::string, std::string, std::string> row;

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "field1");
  EXPECT_EQ(std::get<1>(row), "field2");
  EXPECT_EQ(std::get<2>(row), "");

  ASSERT_TRUE(parser.parseNextLine(row));
  EXPECT_EQ(std::get<0>(row), "value1");
  EXPECT_EQ(std::get<1>(row), "value2");
  EXPECT_EQ(std::get<2>(row), "");
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}