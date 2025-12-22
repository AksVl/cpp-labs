#ifndef CSV_PARSER_EXCEPTION_H
#define CSV_PARSER_EXCEPTION_H

#include <stdexcept>
#include <string>

#define CSV_PARSER_EXCEPTION_MSG "CsvParser error: "
#define LINE_MSG "Error while reading line "
#define COLOUMN_MSG ", column "
#define TOO_FEW_VALUES_MSG "Too few values"
#define TOO_MANY_VALUES_MSG "Too many values"
#define CONVERSION_ERROR_MSG "Conversion error"
#define UNCLOSED_QUOTE_MSG "Unclosed quote"
#define UNEXPECTED_QUOTE_MSG "Unexpected quote in unquoted field"
#define STREAM_ERROR_MSG "Stream read error"
#define END_OF_FILE_MSG "End of file"
#define INVALID_TYPE_MSG "Cannot convert '"
#define TO_REQUIRED_TYPE_MSG "' to required type"
#define TO_BOOL_MSG "' to bool"

class CsvParserException : public std::runtime_error {
public:
  explicit CsvParserException(const std::string &message)
      : std::runtime_error(std::string(CSV_PARSER_EXCEPTION_MSG) + message) {}
};

#endif