#include "src/converters/gain.h"
#include "src/converters/mute.h"
#include "src/core/converter.h"
#include <cmath>
#include <gtest/gtest.h>
#include <memory>

TEST(ConverterStaticTest, SecondsToSamples) {
  EXPECT_EQ(Converter::secondsToSamples(0), 0);
  EXPECT_EQ(Converter::secondsToSamples(1), 44100);
  EXPECT_EQ(Converter::secondsToSamples(2.5), 110250);
}

TEST(ConverterStaticTest, Clamp16) {
  EXPECT_EQ(Converter::clamp16(32767.0), 32767);
  EXPECT_EQ(Converter::clamp16(-32768.0), -32768);
  EXPECT_EQ(Converter::clamp16(1000.0), 1000);
  EXPECT_EQ(Converter::clamp16(40000.0), 32767);
  EXPECT_EQ(Converter::clamp16(-40000.0), -32768);
}

TEST(MuteConverterTest, BasicMute) {
  int16_t buffer[10];
  for (int i = 0; i < 10; ++i)
    buffer[i] = 1000;

  MuteConverter mute(0, 5);

  mute.process(buffer, 10);

  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(buffer[i], 0);
  }
}

TEST(MuteConverterTest, NoMute) {
  int16_t buffer[10];
  for (int i = 0; i < 10; ++i)
    buffer[i] = 1000;

  MuteConverter mute(10, 15);

  mute.process(buffer, 10);

  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(buffer[i], 1000);
  }
}

TEST(GainConverterTest, BasicGain) {
  int16_t buffer[10];
  for (int i = 0; i < 10; ++i)
    buffer[i] = 1000;

  GainConverter gain(0, 5, 2.0);

  gain.process(buffer, 10);

  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(buffer[i], 2000);
  }
}

TEST(GainConverterTest, GainWithClamping) {
  int16_t buffer[3] = {30000, -30000, 1000};

  GainConverter gain(0, 1, 2.0);

  gain.process(buffer, 3);

  EXPECT_EQ(buffer[0], 32767);
  EXPECT_EQ(buffer[1], -32768);
  EXPECT_EQ(buffer[2], 2000);
}

TEST(GainConverterTest, FractionalGain) {
  int16_t buffer[3] = {2000, -2000, 1000};

  GainConverter gain(0, 1, 0.5);

  gain.process(buffer, 3);

  EXPECT_EQ(buffer[0], 1000);
  EXPECT_EQ(buffer[1], -1000);
  EXPECT_EQ(buffer[2], 500);
}

TEST(GainConverterTest, ZeroGain) {
  int16_t buffer[3] = {2000, -2000, 1000};

  GainConverter gain(0, 1, 0.0);

  gain.process(buffer, 3);

  EXPECT_EQ(buffer[0], 0);
  EXPECT_EQ(buffer[1], 0);
  EXPECT_EQ(buffer[2], 0);
}