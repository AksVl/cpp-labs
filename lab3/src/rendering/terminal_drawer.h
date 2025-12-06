#pragma once

#include "env_renderer.h"

#include <string>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>
#include <vector>

typedef struct UIwindow {
  int width;
  int height;
  std::string message;
} UIwindow;

class TerminalDrawer {
private:
  int width;
  int height;
  int UIheight;
  int delay;
  std::string gradient;
  int gradientSize;
  Color uiColor;
  // int getColorPair(short R, short G, short B);

public:
  TerminalDrawer(int width, int height, int delay);
  TerminalDrawer(){};
  ~TerminalDrawer();
  int getWidth();
  int getHeight();
  void setGradient(std::string gradient);
  void setUIColor(Color color);
  UIwindow constructInGameUI(int health);
  UIwindow constructPauseUI();
  void drawGameOverScreen();
  void drawEndScreen(float totalTime, int fragCount);
  void draw(std::vector<std::vector<double>>, float elapsed);
  void draw(Frame frame, float elapsed);
  void drawWithUI(Frame frame, float elapsed, UIwindow ui);
  // void ncursesDraw(Frame frame, float elapsed);
  void output(std::vector<std::string> frame, float elapsed);

  static void getTerminalSize(int &width, int &height);
  static std::string getUIMessageScreen(int width, int height,
                                        std::string message);
};