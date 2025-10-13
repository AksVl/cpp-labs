#include "rendering/terminal_drawer.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>
#include <vector>

using namespace std;

int nMapWidth = 16;
int nMapHeight = 16;

float fPlayerX = 14.7f;
float fPlayerY = 5.09f;
float fPlayerA = 0.0f;
float fFOV = 3.14159f / 4.0f;
float fDepth = 16.0f;
float fSpeed = 5.0f;
//string gradient = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
string gradient = " .-*:+=%@##";
int gradientSize = gradient.size();

void getTerminalSize(int &width, int &height) {
  struct winsize w;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  width = w.ws_col;
  height = w.ws_row;
}

bool isKeyPressed() {
  fd_set readfds;
  struct timeval tv;
  FD_ZERO(&readfds);
  FD_SET(STDIN_FILENO, &readfds);
  tv.tv_sec = 0;
  tv.tv_usec = 0;
  return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv) == 1;
}

char getKey() {
  char c = 0;
  if (isKeyPressed()) {
    read(STDIN_FILENO, &c, 1);
  }
  return c;
}

int main() {
  system("stty raw");
  int nScreenWidth, nScreenHeight;
  getTerminalSize(nScreenWidth, nScreenHeight);
  nScreenHeight--;

  TerminalDrawer drawer(nScreenWidth, nScreenHeight, 16666);

  string map;
  map += "################";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "#...##....##...#";
  map += "#...##....##...#";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "#...##....##...#";
  map += "#...##....##...#";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "################";

  auto tp1 = chrono::system_clock::now();
  auto tp2 = chrono::system_clock::now();

  bool running = true;
  while (running) {
    getTerminalSize(nScreenWidth, nScreenHeight);

    tp2 = chrono::system_clock::now();
    chrono::duration<float> elapsedTime = tp2 - tp1;
    tp1 = tp2;
    float fElapsedTime = elapsedTime.count();

    // Handle keyboard input
    char key = getKey();
    if (key == 'q' || key == 'Q') {
      running = false;
    }
    if (key == 'a' || key == 'A')
      fPlayerA -= (fSpeed * 0.25f) * fElapsedTime;
    if (key == 'd' || key == 'D')
      fPlayerA += (fSpeed * 0.25f) * fElapsedTime;

    // Handle Forwards movement & collision
    if (key == 'w' || key == 'W') {
      fPlayerX += sinf(fPlayerA) * fSpeed * fElapsedTime;
      fPlayerY += cosf(fPlayerA) * fSpeed * fElapsedTime;
      if (map[(int)fPlayerX * nMapWidth + (int)fPlayerY] == '#') {
        fPlayerX -= sinf(fPlayerA) * fSpeed * fElapsedTime;
        fPlayerY -= cosf(fPlayerA) * fSpeed * fElapsedTime;
      }
    }

    // Handle backwards movement & collision
    if (key == 's' || key == 'S') {
      fPlayerX -= sinf(fPlayerA) * fSpeed * fElapsedTime;
      fPlayerY -= cosf(fPlayerA) * fSpeed * fElapsedTime;
      if (map[(int)fPlayerX * nMapWidth + (int)fPlayerY] == '#') {
        fPlayerX += sinf(fPlayerA) * fSpeed * fElapsedTime;
        fPlayerY += cosf(fPlayerA) * fSpeed * fElapsedTime;
      }
    }

    // Clamp player position to prevent out-of-bounds
    fPlayerX = max(0.1f, min((float)nMapWidth - 0.1f, fPlayerX));
    fPlayerY = max(0.1f, min((float)nMapHeight - 0.1f, fPlayerY));

    vector<string> frame(nScreenHeight, string(nScreenWidth, ' '));

    for (int x = 0; x < nScreenWidth; x++) {
      float fRayAngle = (fPlayerA - fFOV / 2.0f) + ((float)x / (float)nScreenWidth) * fFOV;

      float fStepSize = 0.1f;
      float fDistanceToWall = 0.0f;
      bool bHitWall = false;
      bool bBoundary = false;

      float fEyeX = sinf(fRayAngle);
      float fEyeY = cosf(fRayAngle);

      while (!bHitWall && fDistanceToWall < fDepth) {
        fDistanceToWall += fStepSize;
        int nTestX = (int)(fPlayerX + fEyeX * fDistanceToWall);
        int nTestY = (int)(fPlayerY + fEyeY * fDistanceToWall);

        if (nTestX < 0 || nTestX >= nMapWidth || nTestY < 0 || nTestY >= nMapHeight) {
          bHitWall = true;
          fDistanceToWall = fDepth;
        } else {
          if (map[nTestX * nMapWidth + nTestY] == '#') {
            bHitWall = true;

            vector<pair<float, float>> p;
            for (int tx = 0; tx < 2; tx++)
              for (int ty = 0; ty < 2; ty++) {
                float vy = (float)nTestY + ty - fPlayerY;
                float vx = (float)nTestX + tx - fPlayerX;
                float d = sqrt(vx * vx + vy * vy);
                float dot = (fEyeX * vx / d) + (fEyeY * vy / d);
                p.push_back(make_pair(d, dot));
              }

            sort(p.begin(), p.end(),
                 [](const pair<float, float> &left, const pair<float, float> &right) {
                   return left.first < right.first;
                 });

            float fBound = 0.01;
            if (acos(p.at(0).second) < fBound) bBoundary = true;
            if (acos(p.at(1).second) < fBound) bBoundary = true;
            if (acos(p.at(2).second) < fBound) bBoundary = true;
          }
        }
      }

      int nCeiling = (float)(nScreenHeight / 2.0) - nScreenHeight / ((float)fDistanceToWall);
      int nFloor = nScreenHeight - nCeiling;

      // Wall shading using gradient
      char nShade = ' ';
      if (bHitWall && fDistanceToWall < fDepth) {
        // Calculate gradient index (closer = brighter, farther = darker)
        float normalizedDistance = fDistanceToWall / fDepth;
        int gradientIndex = (int)((1.0f - normalizedDistance) * (gradientSize - 1));
        gradientIndex = max(0, min(gradientSize - 1, gradientIndex));
        nShade = gradient[gradientIndex];
      }

      if (bBoundary)
        nShade = ' ';

      for (int y = 0; y < nScreenHeight; y++) {
        if (y <= nCeiling) {
          frame[y][x] = ' ';
        } else if (y > nCeiling && y <= nFloor) {
          frame[y][x] = nShade;
        } else {
          // // Floor shading using gradient
          // float floorDistance = 1.0f - (((float)y - nScreenHeight / 2.0f) / ((float)nScreenHeight / 2.0f));
          // int floorGradientIndex = (int)(floorDistance * (gradientSize - 1));
          // floorGradientIndex = max(0, min(gradientSize - 1, floorGradientIndex));
          // frame[y][x] = gradient[floorGradientIndex];
        }
      }
    }
    drawer.draw(frame, fElapsedTime);
  }
  
  // Restore terminal settings before exit
  system("stty cooked");
  return 0;
}