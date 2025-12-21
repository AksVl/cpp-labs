#ifndef CSV_PARSER_EXCEPTION_H
#define CSV_PARSER_EXCEPTION_H

#include <stdexcept> // Use <stdexcept> for std::runtime_error
#include <string>

#define CSV_PARSER_EXCEPTION_MSG "CsvParser error: "

#define LINE_MSG "Error while reading line "
#define TOO_FEW_VALUES_MSG "Too few values"
#define TOO_MANY_VALUES_MSG "Too many values"
#define CONVERSION_ERROR_MSG "Conversion error"

class CsvParserException : public std::runtime_error {
public:
  explicit CsvParserException(const std::string &message)
      : std::runtime_error(CSV_PARSER_EXCEPTION_MSG + message) {}
};

#endif