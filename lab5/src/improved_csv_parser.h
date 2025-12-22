#ifndef IMPROVED_CSV_PARSER_H
#define IMPROVED_CSV_PARSER_H

#include "exceptions.h"
#include <iosfwd>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct Field {
  std::string value;
  std::size_t column;
};

template <typename... Ts> class ImprovedCsvParser {
public:
  explicit ImprovedCsvParser(std::istream &stream,
                             const std::size_t skipRows = 0,
                             const char rowDelimiter = '\n',
                             const char columnDelimiter = ',',
                             const char quote = '"')
      : stream(stream), skipRows(skipRows), rowDelimiter(rowDelimiter),
        columnDelimiter(columnDelimiter), quote(quote){};

  bool parseNextLine(std::tuple<Ts...> &result) {
    while (currentLineIndex < skipRows) {
      std::string unusedLine;
      if (!std::getline(stream, unusedLine, rowDelimiter)) {
        return false;
      }
      currentLineIndex++;
    }
    auto fields = readLine();
    if (!fields) {
      return false;
    }
    try {
      readTuple(result, fields.value(), std::index_sequence_for<Ts...>{});
    } catch (const CsvParserException &e) {
      throw CsvParserException(std::string(LINE_MSG) +
                               std::to_string(currentLineIndex + 1) + ": " +
                               e.what());
    }
    currentLineIndex++;
    return true;
  }

private:
  std::istream &stream;
  std::size_t skipRows;
  char rowDelimiter;
  char columnDelimiter;
  char quote;

  std::size_t currentLineIndex = 0;

  template <size_t... Indexes>
  void readTuple(std::tuple<Ts...> &tuple, const std::vector<Field> &fields,
                 std::index_sequence<Indexes...>) {
    ((assignField(std::get<Indexes>(tuple), fields.at(Indexes))), ...);
  }

  template <typename T> void assignField(T &field, const Field &fieldObj) {
    std::istringstream stringStream(fieldObj.value);
    stringStream >> field;
    if (stringStream.fail()) {
      throw CsvParserException(
          std::string(LINE_MSG) + std::to_string(currentLineIndex + 1) +
          COLOUMN_MSG + std::to_string(fieldObj.column + 1) + ": " +
          std::string(INVALID_TYPE_MSG) + fieldObj.value +
          TO_REQUIRED_TYPE_MSG);
    }
  }

  void assignField(std::string &field, const Field &fieldObj) {
    field = fieldObj.value;
  }

  void assignField(bool &field, const Field &fieldObj) {
    std::string val = fieldObj.value;
    if (val == "1" || val == "true" || val == "TRUE" || val == "True") {
      field = true;
    } else if (val == "0" || val == "false" || val == "FALSE" ||
               val == "False") {
      field = false;
    } else {
      throw CsvParserException(
          std::string(LINE_MSG) + std::to_string(currentLineIndex + 1) +
          COLOUMN_MSG + std::to_string(fieldObj.column + 1) + ": " +
          std::string(INVALID_TYPE_MSG) + fieldObj.value + TO_BOOL_MSG);
    }
  }
  std::optional<std::vector<Field>> readLine() {
    std::vector<Field> fields;
    std::string currentField;
    bool inQuotes = false;
    std::size_t columnIndex = 0;
    bool lastCharWasDelimiter = false;
    bool lineHasContent = false;

    auto pushField = [&]() -> void {
      fields.emplace_back(Field{currentField, columnIndex});
      currentField.clear();
      columnIndex++;
      lastCharWasDelimiter = false;
      lineHasContent = true;
    };

    while (true) {
      char c;
      if (!stream.get(c)) {
        if (stream.eof()) {
          if (inQuotes) {
            throw CsvParserException(std::string(LINE_MSG) +
                                     std::to_string(currentLineIndex + 1) +
                                     ": " + UNCLOSED_QUOTE_MSG);
          }
          if (lastCharWasDelimiter || !currentField.empty()) {
            pushField();
          }
          if (!lineHasContent) {
            return std::nullopt;
          }
          break;
        }
        throw CsvParserException(STREAM_ERROR_MSG);
      }

      if (inQuotes) {
        if (c == quote) {
          if (stream.peek() == quote) {
            currentField += quote;
            stream.get();
          } else {
            inQuotes = false;
          }
        } else {
          currentField += c;
        }
        lastCharWasDelimiter = false;
      } else {
        if (c == quote) {
          if (!currentField.empty()) {
            throw CsvParserException(std::string(LINE_MSG) +
                                     std::to_string(currentLineIndex + 1) +
                                     ": " + UNEXPECTED_QUOTE_MSG);
          }
          inQuotes = true;
          lineHasContent = true;
        } else if (c == columnDelimiter) {
          pushField();
          lastCharWasDelimiter = true;
        } else if (c == rowDelimiter) {

          if (lastCharWasDelimiter || !currentField.empty()) {
            pushField();
          }
          break;
        } else {
          currentField += c;
          lastCharWasDelimiter = false;
          if (!std::isspace(static_cast<unsigned char>(c))) {
            lineHasContent = true;
          }
        }
      }
    }

    if (inQuotes) {
      throw CsvParserException(std::string(LINE_MSG) +
                               std::to_string(currentLineIndex + 1) + ": " +
                               UNCLOSED_QUOTE_MSG);
    }

    if (!lineHasContent) {
      return std::nullopt;
    }

    if (fields.size() != sizeof...(Ts)) {
      throw CsvParserException(
          std::string(LINE_MSG) + std::to_string(currentLineIndex + 1) + ": " +
          (fields.size() < sizeof...(Ts) ? std::string(TOO_FEW_VALUES_MSG)
                                         : std::string(TOO_MANY_VALUES_MSG)));
    }

    return fields;
  }

public:
  class Iterator {
  public:
    using value_type = std::tuple<Ts...>;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type *;
    using reference = value_type &;
    using iterator_category = std::input_iterator_tag;

    explicit Iterator(ImprovedCsvParser *parser, const bool end = false)
        : parser(parser), atEnd(end) {
      if (!end && parser) {
        if (!parser->parseNextLine(current)) {
          atEnd = true;
        }
      }
    }

    value_type operator*() const { return current; }

    Iterator &operator++() {
      if (atEnd || !parser) {
        atEnd = true;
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
    ImprovedCsvParser *parser;
    value_type current;
    bool atEnd = false;
  };

  Iterator begin() { return Iterator(this); }
  Iterator end() { return Iterator(this, true); }
};

#endif