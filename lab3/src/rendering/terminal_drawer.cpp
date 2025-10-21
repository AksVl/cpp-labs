#include "terminal_drawer.h"
#include <chrono>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>

TerminalDrawer::TerminalDrawer(int width, int height, int delay) {
  system("stty raw");
  this->width = width;
  this->height = height;
  this->delay = delay;
}

TerminalDrawer::~TerminalDrawer() { system("stty cooked"); }

int TerminalDrawer::getWidth() { return width; }

int TerminalDrawer::getHeight() { return height; }

void TerminalDrawer::SetGradient(std::string gradient) {
  this->gradient = gradient;
  this->gradientSize = gradient.size();
}

void TerminalDrawer::draw(std::vector<std::vector<double>> shade_matrix,
                          float elapsed) {
  std::vector<std::string> frame;
  for (int i = 0; i < height; i++) {
    std::string line = "";
    for (int j = 0; j < width; j++) {
      int index = (int)(shade_matrix[i][j] * gradientSize);
      line += gradient[index];
    }
    frame.push_back(line);
  }
  this->output(frame, elapsed);
  usleep(this->delay - elapsed);
}

void TerminalDrawer::draw(Frame frame, float elapsed) {
  std::vector<std::string> terminalFrame;
  for (int i = 0; i < height; i++) {
    std::string line = "";
    for (int j = 0; j < width; j++) {
      int index = (int)(frame.valueMatrix[i][j] * gradientSize);
      line += gradient[index];
    }
    terminalFrame.push_back(line);
  }

  // Output the frame with colors
  std::cout << "\033[2J\033[H";
  for (int i = 0; i < height; i++) {
    if (i < terminalFrame.size()) {
      std::string line = terminalFrame[i];
      short buffR;
      short buffG;
      short buffB;
      for (int j = 0; j < width && j < line.length(); j++) {
        short R = frame.redMatrix[i][j];
        short G = frame.greenMatrix[i][j];
        short B = frame.blueMatrix[i][j];
        if(R != buffR || G != buffG || B != buffB){
          std::cout << "\033[0m";
          std::cout << "\033[38;2;" << R << ";" << G << ";" << B << "m" << line[j];
        }else{
          std::cout << line[j];
        }
        buffR = R;
        buffG = G;
        buffB = B;
      }
      // Fill remaining space if line is shorter than width
      for (int j = line.length(); j < width; j++) {
        std::cout << ' ';
      }
    } else {
      std::cout << std::string(width, ' ');
    }
    // std::cout << std::endl;
  }
  std::cout.flush();
  usleep(this->delay - elapsed);
}

void TerminalDrawer::output(std::vector<std::string> frame, float elapsed) {
  std::cout << "\033[2J\033[H";
  for (int i = 0; i < height; i++) {
    if (i < frame.size()) {
      std::string line = frame[i];
      if (line.length() > width) {
        std::cout << line.substr(0, width);
      } else {
        std::cout << line << std::string(width - line.length(), ' ');
      }
    } else {
      std::cout << std::string(width, ' ');
    }
    std::cout << std::endl;
  }
  std::cout.flush();
}

void TerminalDrawer::getTerminalSize(int &width, int &height) {
  struct winsize w;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  width = w.ws_col;
  height = w.ws_row;
}