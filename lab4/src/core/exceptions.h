#pragma once

#include <exception>
#include <string>

#define CMDLINE_EXCEPTION_MSG "Command line error: "
#define IO_EXCEPTION_MSG "I/O error: "
#define UNSUPPORTED_FORMAT_EXCEPTION_MSG "Unsupported format error: "
#define CONFIG_EXCEPTION_MSG "Config error: "
#define PROCESSING_EXCEPTION_MSG "Processing error: "

class SoundProcessorException : public std::exception {
  std::string message_;

public:
  SoundProcessorException(const std::string &message) : message_(message) {}
  const char *what() const noexcept override { return message_.c_str(); }
};

class CmdlineException : public SoundProcessorException {
public:
  CmdlineException(const std::string &message)
      : SoundProcessorException(CMDLINE_EXCEPTION_MSG + message) {}
};

class IoException : public SoundProcessorException {
public:
  IoException(const std::string &message)
      : SoundProcessorException(IO_EXCEPTION_MSG + message) {}
};

class UnsupportedFormatException : public SoundProcessorException {
public:
  UnsupportedFormatException(const std::string &message)
      : SoundProcessorException(UNSUPPORTED_FORMAT_EXCEPTION_MSG + message) {}
};

class ConfigException : public SoundProcessorException {
public:
  ConfigException(const std::string &message)
      : SoundProcessorException(CONFIG_EXCEPTION_MSG + message) {}
};

class ProcessingException : public SoundProcessorException {
public:
  ProcessingException(const std::string &message)
      : SoundProcessorException(PROCESSING_EXCEPTION_MSG + message) {}
};
