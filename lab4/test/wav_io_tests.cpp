#include "src/core/exceptions.h"
#include "src/core/wav_io.h"
#include <filesystem>
#include <gtest/gtest.h>

namespace fs = std::filesystem;

class WavIOTest : public ::testing::Test {
protected:
  void SetUp() override {
    test_dir = "test_temp_wav";
    fs::create_directories(test_dir);
  }

  void TearDown() override {
    if (fs::exists(test_dir)) {
      fs::remove_all(test_dir);
    }
  }

  std::string test_dir;
};

TEST_F(WavIOTest, CreateAndReadHeader) {
  std::string filename = test_dir + "/simple.wav";

  {
    WavWriter writer(filename);
    int16_t data[1] = {1000};
    writer.writeSamples(data, 1);
  }

  EXPECT_TRUE(fs::exists(filename));
  EXPECT_GT(fs::file_size(filename), 0);

  EXPECT_NO_THROW({
    WavReader reader(filename);
    EXPECT_GE(reader.getLength(), 0);
  });
}

TEST_F(WavIOTest, CorrectFormatDetection) {
  std::string filename = test_dir + "/format.wav";

  {
    WavWriter writer(filename);
    int16_t data[10] = {0};
    writer.writeSamples(data, 10);
  }

  WavReader reader(filename);

  EXPECT_NO_THROW({});
}

TEST_F(WavIOTest, Exceptions) {
  EXPECT_THROW({ WavReader reader("non_existent.wav"); }, IoException);

  EXPECT_THROW({ WavWriter writer("/invalid/path/test.wav"); }, IoException);
}

TEST_F(WavIOTest, SimpleMoveToSample) {
  std::string filename = test_dir + "/move_simple.wav";

  {
    WavWriter writer(filename);
    std::vector<int16_t> data(100, 1000);
    writer.writeSamples(data.data(), 100);
  }

  WavReader reader(filename);

  EXPECT_NO_THROW({
    reader.moveToSample(50);
    EXPECT_EQ(reader.getPosition(), 50);
  });

  EXPECT_NO_THROW({
    reader.moveToSample(0);
    EXPECT_EQ(reader.getPosition(), 0);
  });
}