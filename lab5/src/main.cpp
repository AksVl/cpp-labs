#include "csv_parser.h"
#include "tuple_output.h"
#include <iostream>
#include <sstream>
#include <string>

int main() {
  // Test 1: Basic CSV parsing
  std::cout << "=== Test 1: Basic CSV Parsing ===" << std::endl;
  std::string csv_data = "John,25,72.5,Engineer\n"
                         "Alice,30,65.2,Doctor\n"
                         "Bob,35,80.1\n";

  std::istringstream stream1(csv_data);
  CsvParser<std::string, int, double, std::string> parser1(stream1);

  for (const auto &row : parser1) {
    std::cout << row << std::endl;
  }

  // Test 2: CSV with header row (skip first row)
  std::cout << "\n=== Test 2: CSV with Header (skip 1 row) ===" << std::endl;
  std::string csv_with_header = "Name,Age,Weight,Profession\n"
                                "John,25,72.5,Engineer\n"
                                "Alice,30,65.2,Doctor\n";

  std::istringstream stream2(csv_with_header);
  CsvParser<std::string, int, double, std::string> parser2(stream2,
                                                           1); // Skip header

  for (const auto &row : parser2) {
    std::cout << row << std::endl;
  }

  // Test 3: Different data types
  std::cout << "\n=== Test 3: Different Data Types ===" << std::endl;
  std::string mixed_data = "true,42,3.14,Hello\n"
                           "false,100,2.718,World\n";

  std::istringstream stream3(mixed_data);
  CsvParser<bool, int, double, std::string> parser3(stream3);

  for (const auto &row : parser3) {
    std::cout << row << std::endl;
    // Access tuple elements
    auto [b, i, d, s] = row;
    std::cout << "  Extracted: bool=" << b << ", int=" << i << ", double=" << d
              << ", string=" << s << std::endl;
  }

  // Test 4: Empty CSV
  std::cout << "\n=== Test 4: Empty CSV ===" << std::endl;
  std::string empty_csv = "";
  std::istringstream stream4(empty_csv);
  CsvParser<int, std::string> parser4(stream4);

  for (const auto &row : parser4) {
    std::cout << row << std::endl; // Should not execute
  }
  std::cout << "No rows in empty CSV (as expected)" << std::endl;

  // Test 5: Manual iteration using iterator
  std::cout << "\n=== Test 5: Manual Iterator Usage ===" << std::endl;
  std::string simple_csv = "1,Apple\n2,Banana\n3,Cherry\n";
  std::istringstream stream5(simple_csv);
  CsvParser<int, std::string> parser5(stream5);

  auto it = parser5.begin();
  auto end = parser5.end();

  while (it != end) {
    std::cout << *it << std::endl;
    ++it;
  }
  return 0;
}