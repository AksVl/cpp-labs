#include "src/core/exceptions.h"
#include "src/core/sound_processor.h"
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

namespace fs = std::filesystem;

class SoundProcessorTest : public ::testing::Test {
protected:
  void SetUp() override {
    test_dir = "test_temp_soundproc";
    fs::create_directories(test_dir);
  }

  void TearDown() override {
    if (fs::exists(test_dir)) {
      fs::remove_all(test_dir);
    }
  }

  std::string test_dir;
};

TEST_F(SoundProcessorTest, ConstructorValidArguments) {
  const char *argv[] = {"sound_processor", "-c", "config.txt", "output.wav",
                        "input1.wav"};
  int argc = 5;

  EXPECT_NO_THROW(
      { SoundProcessor processor(argc, const_cast<char **>(argv)); });
}

TEST_F(SoundProcessorTest, ConstructorNoArgumentsThrows) {
  const char *argv[] = {"sound_processor"};
  int argc = 1;

  EXPECT_THROW(
      { SoundProcessor processor(argc, const_cast<char **>(argv)); },
      CmdlineException);
}

TEST_F(SoundProcessorTest, ConstructorHelpFlagShowsHelp) {
  const char *argv[] = {"sound_processor", "-h"};
  int argc = 2;

  SoundProcessor processor(argc, const_cast<char **>(argv));

  testing::internal::CaptureStdout();
  processor.run();
  std::string output = testing::internal::GetCapturedStdout();

  EXPECT_FALSE(output.empty());
  EXPECT_TRUE(output.find("Usage:") != std::string::npos);
}

TEST_F(SoundProcessorTest, ConstructorHelpWithOtherArgsThrows) {
  const char *argv[] = {"sound_processor", "-h", "extra_arg"};
  int argc = 3;

  EXPECT_THROW(
      { SoundProcessor processor(argc, const_cast<char **>(argv)); },
      CmdlineException);
}

TEST_F(SoundProcessorTest, ConstructorTooFewArgumentsThrows) {
  const char *argv[] = {"sound_processor", "-c", "config.txt"};
  int argc = 3;

  EXPECT_THROW(
      { SoundProcessor processor(argc, const_cast<char **>(argv)); },
      CmdlineException);
}

TEST_F(SoundProcessorTest, ConstructorUnknownFlagThrows) {
  const char *argv[] = {"sound_processor", "-x", "file.txt"};
  int argc = 3;

  EXPECT_THROW(
      { SoundProcessor processor(argc, const_cast<char **>(argv)); },
      CmdlineException);
}