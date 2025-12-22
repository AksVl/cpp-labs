#ifndef CSV_PARSER_H
#define CSV_PARSER_H

#include "exceptions.h"
#include <iosfwd>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

template <typename... Ts> class CsvParser {
public:
  CsvParser(std::istream &stream, const size_t skip_rows = 0)
      : stream(stream), skip_rows(skip_rows) {}

  bool parseNextLine(std::tuple<Ts...> &result) {
    while (nextLineIndex < skip_rows) {
      std::string unused_line;
      if (!std::getline(stream, unused_line)) {
        return false;
      }
      nextLineIndex++;
    }
    std::string line;
    if (!std::getline(stream, line)) {
      return false;
    }
    std::istringstream lineStream(line);
    try {
      readTuple(result, lineStream, std::index_sequence_for<Ts...>{});
    } catch (const CsvParserException &error) {
      throw CsvParserException(std::string(LINE_MSG) +
                               std::to_string(nextLineIndex + 1) + ": " +
                               error.what());
    }
    nextLineIndex++;
    return true;
  }

  class Iterator {
  public:
    using value_type = std::tuple<Ts...>;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type *;
    using reference = value_type &;
    using iterator_category = std::input_iterator_tag;

    explicit Iterator(CsvParser *parser, const bool end = false)
        : parser(parser), atEnd(end) {
      if (!end) {
        if (!parser->parseNextLine(current)) {
          atEnd = true;
        }
      }
    }

    value_type operator*() const { return current; }

    Iterator &operator++() {
      if (atEnd) {
        return *this;
      }
      if (!parser->parseNextLine(current)) {
        atEnd = true;
      }
      return *this;
    }
    bool operator==(const Iterator &other) const {
      return atEnd == other.atEnd;
    }
    bool operator!=(const Iterator &other) const { return !(*this == other); }

  private:
    CsvParser *parser;
    value_type current;
    bool atEnd = false;
  };

  Iterator begin() { return Iterator(this); }
  Iterator end() { return Iterator(this, true); }

private:
  std::istream &stream;
  int nextLineIndex = 0;
  size_t skip_rows = 0;

  template<typename T>
  void assignField(T& field, const std::string& str) {
    std::istringstream ss(str);
    ss >> field;
    if (ss.fail()) {
      throw CsvParserException(CONVERSION_ERROR_MSG);
    }
  }

  void assignField(std::string& field, const std::string& str) {
    field = str;
  }

  template <size_t... Index>
  void readTuple(std::tuple<Ts...> &tuple, std::istream &stringStream,
                 std::index_sequence<Index...>) {
    std::string field;
    std::vector<std::string> fields;
    while (std::getline(stringStream, field, ',')) {
      fields.push_back(field);
    }
    if (fields.size() < sizeof...(Ts)) {
      throw CsvParserException(TOO_FEW_VALUES_MSG);
    }
    if (fields.size() > sizeof...(Ts)) {
      throw CsvParserException(TOO_MANY_VALUES_MSG);
    }
    try {
      size_t i = 0;
      ((assignField(std::get<Index>(tuple), fields[i++])), ...);
    } catch (...) {
      throw CsvParserException(CONVERSION_ERROR_MSG);
    }
  }
};

#endif