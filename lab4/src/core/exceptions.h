#pragma once

#include <exception>
#include <string>

#define CMDLINE_EXCEPTION_MSG "Command line error: "
#define IO_EXCEPTION_MSG "I/O error: "
#define UNSUPPORTED_FORMAT_EXCEPTION_MSG "Unsupported format error: "
#define CONFIG_EXCEPTION_MSG "Config error: "
#define PROCESSING_EXCEPTION_MSG "Processing error: "
#define UNKNOWN_EXCEPTION_MSG "Unknown error: "

// config exceptions
#define UNREGISTERED_CONVERTER_MSG "unknown converter name"
#define ARGUMENTS_SIGNATURE_MISMATCH_MSG                                       \
  "arguments don't match expected signature"
#define ARGUMENT_INDEX_OUT_OF_RANGE_MSG "argument index out of range"
#define UNEXPECTED_INPUT_ARGUMENT_FORMAT_MSG "unexpected input argument format"
#define UNABLE_TO_USE_MAIN_INPUT_AS_SECONDARY_MSG "unable to use main input as secondary"

// io exceptions
#define UNABLE_TO_OPEN_MSG "cannot open "
#define UNABLE_TO_READ_HEADER_MSG "cannot read header "
#define UNSUPPORTED_FORMAT_HEADER_MSG                                          \
  "file's header does not match expected format header "
#define OUT_OF_RANGE_SAMPLE_MSG "cannot move to a sample that is out of range "
#define UNABLE_TO_OPEN_CONFIG_FILE_MSG "cannot open config file "

// cmdline exceptions
#define NO_ARGUMENTS_MSG "no arguments provided. Use -h for help."
#define HELP_FLAG_COMBINED_WITH_ARGUMENTS_MSG                                  \
  "help flag cannot be combined with other arguments"
#define TOO_FEW_ARGUMENTS_MSG "too few arguments provided for -c flag"
#define UNKNOWN_FLAG_MSG "unknown flag "
#define UNEXPECTED_AUDIOFILE_FORMAT_MSG "audio file must have .wav extension: "
#define MISSING_CONFIG_STATED_INPUT_MSG                                        \
  "missing input file argument stated in config"

class SoundProcessorException : public std::exception {
  std::string message_;

public:
  SoundProcessorException(const std::string &message) : message_(message) {}
  const char *what() const noexcept override { return message_.c_str(); }
};

class CmdlineException : public SoundProcessorException {
public:
  CmdlineException(const std::string &message)
      : SoundProcessorException(message) {}
};

class IoException : public SoundProcessorException {
public:
  IoException(const std::string &message) : SoundProcessorException(message) {}
};

class UnsupportedFormatException : public SoundProcessorException {
public:
  UnsupportedFormatException(const std::string &message)
      : SoundProcessorException(message) {}
};

class ConfigException : public SoundProcessorException {
public:
  ConfigException(const std::string &message)
      : SoundProcessorException(message) {}
};

class ProcessingException : public SoundProcessorException {
public:
  ProcessingException(const std::string &message)
      : SoundProcessorException(message) {}
};
