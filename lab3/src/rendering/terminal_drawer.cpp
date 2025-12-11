#include "terminal_drawer.h"
#include <chrono>
#include <iostream>
// #include <ncurses.h>
#include <format>
#include <string>
#include <unistd.h>
#include <unordered_map>
#include <vector>

#define GAME_OVER_MESSAGE "GAME OVER"
#define GAME_OVER_MESSAGE_LENGTH 11
#define GAME_OVER_COLOR_R 255
#define GAME_OVER_COLOR_G 0
#define GAME_OVER_COLOR_B 0

#define DEFAULT_UI_COLOR_R 255
#define DEFAULT_UI_COLOR_G 255
#define DEFAULT_UI_COLOR_B 255

#define HEALTH_IDICATION "HEALTH: "
#define HEALTH_IDICATION_LENGTH 8
#define PAUSED_IDICATION "PAUSED"
#define PAUSED_IDICATION_LENGTH 7
#define ENDGAME_MESSAGE "MAP COMPLETED"
#define ENDGAME_MESSAGE_LENGTH 15

#define RESTART_EXIT_KEYS_MESSAGE "PRESS R TO RESTART, T TO EXIT"
#define RESTART_EXIT_KEYS_MESSAGE_LENGTH 29

using namespace std;

TerminalDrawer::TerminalDrawer(int width, int height, int delay) {
  // system("stty raw");
  // initscr();
  //  start_color();
  this->width = width;
  this->height = height;
  this->delay = delay;
  setUIColor({DEFAULT_UI_COLOR_R, DEFAULT_UI_COLOR_G, DEFAULT_UI_COLOR_B});
}

TerminalDrawer::~TerminalDrawer() {
  cout << endl;
  cout << "\033[?25h";
  cout << "\033[2J\033[1;1H";
  //   system("stty cooked");
  //   endwin();
}

int TerminalDrawer::getWidth() { return width; }

int TerminalDrawer::getHeight() { return height; }

void TerminalDrawer::setGradient(std::string gradient) {
  this->gradient = gradient;
  this->gradientSize = gradient.size();
}

void TerminalDrawer::setUIColor(Color color) { this->uiColor = color; }

void TerminalDrawer::drawGameOverScreen() {
  // cout << "\033[2J\033[1;1H";
  string padding =
      string((width * (height - 1) - GAME_OVER_MESSAGE_LENGTH) / 2 + 1, ' ');
  // std::cout << "\033[2J\033[H";
  string padding1 = string((width - RESTART_EXIT_KEYS_MESSAGE_LENGTH) / 2, ' ');

  cout << "\033[38;2;" << GAME_OVER_COLOR_R << ";" << GAME_OVER_COLOR_G << ";"
       << GAME_OVER_COLOR_B << "m" << padding << GAME_OVER_MESSAGE << padding
       << endl
       << padding1 << RESTART_EXIT_KEYS_MESSAGE;
  cout.flush();
}

void TerminalDrawer::drawEndScreen(float totalTime, int fragCount) {
  // cout << "\033[2J\033[1;1H";
  int hours, minutes, seconds;
  hours = (int)totalTime / 3600;
  minutes = (int)totalTime / 60;
  seconds = (int)totalTime % 60;

  cout << "\033[2J\033[1;1H";
  string padding1 = string(
      (width * (height - (height % 2 + 1)) - ENDGAME_MESSAGE_LENGTH) / 2 + 1,
      ' ');
  string padding2 = string(
      (width * (height - (height % 2 + 1) - 3) - ENDGAME_MESSAGE_LENGTH) / 2 +
          1,
      ' ');
  string padding3 = string((width - RESTART_EXIT_KEYS_MESSAGE_LENGTH) / 2, ' ');

  string timeString = hours == 0 ? "TIME: " + format("{:02d}", minutes) + ":" +
                                       format("{:02d}", seconds)
                                 : "TIME: " + format("{:02d}", hours) + ":" +
                                       format("{:02d}", minutes) + ":" +
                                       format("{:02d}", seconds);
  string fragsString = "FRAGS: " + to_string(fragCount);

  cout << "\033[38;2;" << this->uiColor.R << ";" << this->uiColor.G << ";"
       << this->uiColor.B << "m" << padding1 << ENDGAME_MESSAGE << padding2
       << endl;
  cout << timeString << endl;
  cout << fragsString << endl;
  cout << padding3 << RESTART_EXIT_KEYS_MESSAGE;
  cout.flush();
}

UIwindow TerminalDrawer::constructInGameUI(int health) {
  UIwindow ui;
  ui.width = this->width;
  ui.height = 1;
  string message = HEALTH_IDICATION + std::to_string(health);
  string padding = string((width - message.size()) / 2, ' ');
  ui.message = padding + message + padding;
  return ui;
}

UIwindow TerminalDrawer::constructPauseUI() {
  UIwindow ui;
  ui.width = this->width;
  ui.height = 1;
  string padding = string((width - PAUSED_IDICATION_LENGTH) / 2, ' ');
  ui.message = padding + PAUSED_IDICATION + padding;
  return ui;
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
        if (R != buffR || G != buffG || B != buffB) {
          std::cout << "\033[0m";
          std::cout << "\033[38;2;" << R << ";" << G << ";" << B << "m"
                    << line[j];
        } else {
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
  std::cout << "\033[?25l";
  std::cout.flush();
  usleep(this->delay - elapsed);
}

void TerminalDrawer::drawWithUI(Frame frame, float elapsed, UIwindow ui) {
  std::vector<std::string> terminalFrame;
  for (int i = 0; i < height - ui.height; i++) {
    std::string line = "";
    for (int j = 0; j < width; j++) {
      int index = (int)(frame.valueMatrix[i][j] * gradientSize);
      line += gradient[index];
    }
    terminalFrame.push_back(line);
  }

  // Output the frame with colors
  std::cout << "\033[2J\033[H";
  for (int i = 0; i < height - ui.height; i++) {
    if (i < terminalFrame.size()) {
      std::string line = terminalFrame[i];
      short buffR;
      short buffG;
      short buffB;
      for (int j = 0; j < width && j < line.length(); j++) {
        short R = frame.redMatrix[i][j];
        short G = frame.greenMatrix[i][j];
        short B = frame.blueMatrix[i][j];
        if (R != buffR || G != buffG || B != buffB) {
          std::cout << "\033[0m";
          std::cout << "\033[38;2;" << R << ";" << G << ";" << B << "m"
                    << line[j];
        } else {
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
  // for (int i = height - ui.height; i < height; i++) {
  //   std::cout << "\033[0m";
  //   std::cout << "\033[38;2;0;0;0m";
  //   std::cout << std::string(width, ' ');
  // }
  // std::cout << "\033[0m";
  short uiR = this->uiColor.R;
  short uiG = this->uiColor.G;
  short uiB = this->uiColor.B;
  std::cout << "\033[38;2;" << uiR << ";" << uiG << ";" << uiB << "m";
  std::cout << ui.message;
  std::cout << "\033[?25l";
  std::cout.flush();
  usleep(this->delay - elapsed);
}

// int TerminalDrawer::getColorPair(short R, short G, short B) {
//   // Create a unique key for this RGB combination
//   int color_key = (R << 16) | (G << 8) | B;

//   // Check if we already have this color pair
//   std::unordered_map<int, int> color_map;
//   int next_color_pair = 1;

//   if (color_map.find(color_key) == color_map.end()) {
//     // Initialize new color if we haven't reached the limit
//     if (next_color_pair < COLOR_PAIRS) {
//       init_color(next_color_pair, R * 1000 / 255, G * 1000 / 255,
//                  B * 1000 / 255);
//       init_pair(next_color_pair, next_color_pair, COLOR_BLACK);
//       color_map[color_key] = next_color_pair++;
//     } else {
//       // Fallback to grayscale if we run out of color pairs
//       int gray = (R + G + B) / 3;
//       return gray > 128 ? 1 : 2; // Assuming pair 1=white, 2=black
//     }
//   }
//   return color_map[color_key];
// }

// void TerminalDrawer::ncursesDraw(Frame frame, float elapsed) {
//   for (int i = 0; i < height && i < frame.valueMatrix.size(); i++) {
//     for (int j = 0; j < width && j < frame.valueMatrix[i].size(); j++) {
//       int char_index = (int)(frame.valueMatrix[i][j] * gradientSize);
//       char display_char = gradient[char_index];
//       short R = frame.redMatrix[i][j];
//       short G = frame.greenMatrix[i][j];
//       short B = frame.blueMatrix[i][j];
//       int color_pair = getColorPair(R, G, B);
//       attron(COLOR_PAIR(color_pair));
//       mvaddch(i, j, display_char);
//       attroff(COLOR_PAIR(color_pair));
//     }
//   }
//   refresh();
//   usleep(this->delay - elapsed);
// }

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

std::string TerminalDrawer::getUIMessageScreen(int width, int height,
                                               std::string message) {
  std::string screenMessage;
  for (int i = 0; i < (width * height) / 2 - (width / 2 + (message.size() / 2));
       i++) {
    screenMessage += " ";
  }
  screenMessage += message;
  for (int i = 0; i < (width * height) / 2 - (width / 2 + (message.size() / 2));
       i++) {
    screenMessage += " ";
  }
  return screenMessage;
}