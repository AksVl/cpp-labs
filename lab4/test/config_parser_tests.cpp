#include "src/core/config_parser.h"
#include "src/core/exceptions.h"
#include "src/core/registry.h"
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>

namespace fs = std::filesystem;

class ConfigParserTest : public ::testing::Test {
protected:
  void SetUp() override {
    test_dir = "test_temp_config";
    fs::create_directories(test_dir);
  }

  void TearDown() override {
    if (fs::exists(test_dir)) {
      fs::remove_all(test_dir);
    }
  }

  std::string createConfigFile(const std::string &content) {
    std::string filename = test_dir + "/config.txt";
    std::ofstream file(filename);
    file << content;
    file.close();
    return filename;
  }

  void createTestWavFile(const std::string &filename,
                         int duration_seconds = 1) {
    std::ofstream file(filename, std::ios::binary);
    file.write("RIFF", 4);
    uint32_t chunkSize = 36 + duration_seconds * 44100 * sizeof(int16_t);
    file.write(reinterpret_cast<char *>(&chunkSize), 4);
    file.write("WAVE", 4);
    file.write("fmt ", 4);
    uint32_t subchunk1Size = 16;
    file.write(reinterpret_cast<char *>(&subchunk1Size), 4);
    uint16_t audioFormat = 1;
    file.write(reinterpret_cast<char *>(&audioFormat), 2);
    uint16_t numChannels = 1;
    file.write(reinterpret_cast<char *>(&numChannels), 2);
    uint32_t sampleRate = 44100;
    file.write(reinterpret_cast<char *>(&sampleRate), 4);
    uint32_t byteRate = 88200;
    file.write(reinterpret_cast<char *>(&byteRate), 4);
    uint16_t blockAlign = 2;
    file.write(reinterpret_cast<char *>(&blockAlign), 2);
    uint16_t bitsPerSample = 16;
    file.write(reinterpret_cast<char *>(&bitsPerSample), 2);
    file.write("data", 4);
    uint32_t dataSize = duration_seconds * 44100 * sizeof(int16_t);
    file.write(reinterpret_cast<char *>(&dataSize), 4);
    std::vector<int16_t> zeros(duration_seconds * 44100, 0);
    file.write(reinterpret_cast<char *>(zeros.data()),
               zeros.size() * sizeof(int16_t));
    file.close();
  }

  std::string test_dir;
};

TEST(ArgumentsParserTest, GetIntArgument) {
  std::vector<std::string> input_files = {"input1.wav", "input2.wav"};
  ArgumentsParser parser("1 2 3", input_files);

  EXPECT_EQ(parser.size(), 3);
  EXPECT_EQ(parser.getIntArgument(0), 1);
  EXPECT_EQ(parser.getIntArgument(1), 2);
  EXPECT_EQ(parser.getIntArgument(2), 3);
}

TEST(ArgumentsParserTest, GetDoubleArgument) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("1.5 2.0 -3.14", input_files);

  EXPECT_DOUBLE_EQ(parser.getDoubleArgument(0), 1.5);
  EXPECT_DOUBLE_EQ(parser.getDoubleArgument(1), 2.0);
  EXPECT_DOUBLE_EQ(parser.getDoubleArgument(2), -3.14);
}

TEST(ArgumentsParserTest, GetStringArgument) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("mute 1 2", input_files);

  EXPECT_EQ(parser.getStringArgument(0), "mute");
  EXPECT_EQ(parser.getStringArgument(1), "1");
  EXPECT_EQ(parser.getStringArgument(2), "2");
}

TEST(ArgumentsParserTest, GetInputFilenameValid) {
  std::vector<std::string> input_files = {"input1.wav", "input2.wav",
                                          "input3.wav"};
  ArgumentsParser parser("$1 $2 $3", input_files);

  EXPECT_EQ(parser.getInputFilename(0), "input1.wav");
  EXPECT_EQ(parser.getInputFilename(1), "input2.wav");
  EXPECT_EQ(parser.getInputFilename(2), "input3.wav");
}

TEST(ArgumentsParserTest, GetInputFilenameInvalidFormatThrows) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("input.wav", input_files);

  EXPECT_THROW(parser.getInputFilename(0), ConfigException);
}

TEST(ArgumentsParserTest, GetInputFilenameOutOfRangeThrows) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("$2", input_files);

  EXPECT_THROW(parser.getInputFilename(0), ConfigException);
}

TEST(ArgumentsParserTest, GetInputFilenameZeroThrows) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("$0", input_files);

  EXPECT_THROW(parser.getInputFilename(0), ConfigException);
}

TEST(ArgumentsParserTest, GetInputFilenameNegativeThrows) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("$-1", input_files);

  EXPECT_THROW(parser.getInputFilename(0), ConfigException);
}

TEST(ArgumentsParserTest, GetInputFilenameNotNumberThrows) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("$abc", input_files);

  EXPECT_THROW(parser.getInputFilename(0), ConfigException);
}

TEST(ArgumentsParserTest, ArgumentsOutOfRangeThrows) {
  std::vector<std::string> input_files = {"input1.wav"};
  ArgumentsParser parser("1", input_files);

  EXPECT_THROW(parser.getIntArgument(1), ConfigException);
  EXPECT_THROW(parser.getDoubleArgument(1), ConfigException);
  EXPECT_THROW(parser.getStringArgument(1), ConfigException);
  EXPECT_THROW(parser.getIntArgument(-1), ConfigException);
}

TEST(ConfigLineTest, ParseConverterWithArguments) {
  std::vector<std::string> input_files = {"input1.wav", "input2.wav"};
  ConfigLine line("mute 1 3", input_files);

  EXPECT_EQ(line.converterName, "mute");
  EXPECT_EQ(line.arguments.size(), 2);
  EXPECT_EQ(line.arguments.getIntArgument(0), 1);
  EXPECT_EQ(line.arguments.getIntArgument(1), 3);
}

TEST(ConfigLineTest, ParseConverterWithoutArguments) {
  std::vector<std::string> input_files = {"input1.wav"};
  ConfigLine line("mute", input_files);

  EXPECT_EQ(line.converterName, "mute");
  EXPECT_EQ(line.arguments.size(), 0);
}

TEST(ConfigLineTest, ParseConverterWithMixedArguments) {
  std::vector<std::string> input_files = {"input1.wav", "input2.wav"};
  ConfigLine line("gain 0 5 2.5", input_files);

  EXPECT_EQ(line.converterName, "gain");
  EXPECT_EQ(line.arguments.size(), 3);
  EXPECT_EQ(line.arguments.getIntArgument(0), 0);
  EXPECT_EQ(line.arguments.getIntArgument(1), 5);
  EXPECT_DOUBLE_EQ(line.arguments.getDoubleArgument(2), 2.5);
}

TEST(ConfigLineTest, ParseConverterWithInputFileReference) {
  std::vector<std::string> input_files = {"input1.wav", "input2.wav"};
  ConfigLine line("mix $2 3", input_files);

  EXPECT_EQ(line.converterName, "mix");
  EXPECT_EQ(line.arguments.size(), 2);
  EXPECT_EQ(line.arguments.getInputFilename(0), "input2.wav");
  EXPECT_EQ(line.arguments.getIntArgument(1), 3);
}

TEST_F(ConfigParserTest, ParseValidConfigFile) {
  createTestWavFile(test_dir + "/input1.wav");
  createTestWavFile(test_dir + "/input2.wav");

  std::string config = "mute 1 3\n"
                       "gain 0 5 1.5\n";

  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav",
                                          test_dir + "/input2.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_NO_THROW({
    auto converters = parser.parse(filename, std::move(registry));
    EXPECT_EQ(converters.size(), 2);
  });
}

TEST_F(ConfigParserTest, ParseConfigFileWithComments) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "# This is a comment\n"
                       "mute 1 3  # Inline comment\n"
                       "\n"
                       "gain 0 5 2.0\n";

  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_NO_THROW({
    auto converters = parser.parse(filename, std::move(registry));
    EXPECT_EQ(converters.size(), 2);
  });
}

TEST_F(ConfigParserTest, ParseEmptyConfigFile) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "";
  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_NO_THROW({
    auto converters = parser.parse(filename, std::move(registry));
    EXPECT_EQ(converters.size(), 0);
  });
}

TEST_F(ConfigParserTest, ParseConfigFileWithOnlyComments) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "# Comment 1\n"
                       "# Comment 2\n"
                       "  # Comment with spaces\n";

  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_NO_THROW({
    auto converters = parser.parse(filename, std::move(registry));
    EXPECT_EQ(converters.size(), 0);
  });
}

TEST_F(ConfigParserTest, ParseNonExistentFileThrows) {
  createTestWavFile(test_dir + "/input1.wav");

  std::vector<std::string> input_files = {test_dir + "/input1.wav"};
  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_THROW(
      { parser.parse("non_existent_config.txt", std::move(registry)); },
      IoException);
}

TEST_F(ConfigParserTest, ParseConfigFileWithUnknownConverterThrows) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "unknown_converter 1 2 3\n";
  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_THROW(
      { parser.parse(filename, std::move(registry)); }, ConfigException);
}

TEST_F(ConfigParserTest, ParseConfigFileWithInvalidArgumentsThrows) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "gain 0 5 not_a_number\n";
  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_THROW(
      { parser.parse(filename, std::move(registry)); }, ConfigException);
}

TEST_F(ConfigParserTest, ParseConfigFileWithMissingInputFileThrows) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "mix $2 0\n";
  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_THROW(
      { parser.parse(filename, std::move(registry)); }, ConfigException);
}

TEST_F(ConfigParserTest, ParseConfigFileWithInvalidInputFormatThrows) {
  createTestWavFile(test_dir + "/input1.wav");

  std::string config = "mix input.wav 0\n";
  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_THROW(
      { parser.parse(filename, std::move(registry)); }, ConfigException);
}

TEST_F(ConfigParserTest, ParseConfigWithMixConverter) {
  createTestWavFile(test_dir + "/input1.wav");
  createTestWavFile(test_dir + "/input2.wav");

  std::string config = "mix $2 0\n";
  std::string filename = createConfigFile(config);
  std::vector<std::string> input_files = {test_dir + "/input1.wav",
                                          test_dir + "/input2.wav"};

  ConfigParser parser(input_files);
  auto registry = std::make_unique<ConverterRegistry>();

  EXPECT_NO_THROW({
    auto converters = parser.parse(filename, std::move(registry));
    EXPECT_EQ(converters.size(), 1);
  });
}

TEST(ArgumentsParserTest, LongArgumentString) {
  std::vector<std::string> input_files = {"input1.wav"};
  std::string longArg = "arg1 arg2 arg3 arg4 arg5 arg6 arg7 arg8 arg9 arg10";
  ArgumentsParser parser(longArg, input_files);

  EXPECT_EQ(parser.size(), 10);
  EXPECT_EQ(parser.getStringArgument(0), "arg1");
  EXPECT_EQ(parser.getStringArgument(9), "arg10");
}