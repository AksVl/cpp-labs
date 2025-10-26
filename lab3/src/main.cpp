#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>
#include <vector>
#include "rendering/terminal_drawer.h"
#include "rendering/env_renderer.h"

using namespace std;

int mapWidth = 16;
int mapHeight = 16;

float playerX = 8.0f;
float playerY = 8.0f;
float playerAngle = 0.0f;
float FOV = 3.14159f / 4.0f;
float Depth = 24.0f;
float fSpeed = 5.0f;
//" `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
//" .-*:+=%@##"";
//string gradient = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";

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
  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);
  screenHeight--;

  TerminalDrawer drawer(screenWidth, screenHeight, 16666);
  //string gradient = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
  string gradient = " .-*:+=%@#";
  //string gradient = " ##";
  drawer.SetGradient(gradient);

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
    TerminalDrawer::getTerminalSize(screenWidth, screenHeight);

    tp2 = chrono::system_clock::now();
    chrono::duration<float> chronoElapsedTime = tp2 - tp1;
    tp1 = tp2;
    float elapsedTime = chronoElapsedTime.count();

    // Handle keyboard input
    char key = getKey();
    if (key == 'q' || key == 'Q') {
      running = false;
    }
    if (key == 'a' || key == 'A')
      playerAngle -= (fSpeed * 0.25f) * elapsedTime;
    if (key == 'd' || key == 'D')
      playerAngle += (fSpeed * 0.25f) * elapsedTime;

    // Handle Forwards movement & collision
    if (key == 'w' || key == 'W') {
      playerX += sinf(playerAngle) * fSpeed * elapsedTime;
      playerY += cosf(playerAngle) * fSpeed * elapsedTime;
      if (map[(int)playerX * mapWidth + (int)playerY] == '#') {
        playerX -= sinf(playerAngle) * fSpeed * elapsedTime;
        playerY -= cosf(playerAngle) * fSpeed * elapsedTime;
      }
    }

    // Handle backwards movement & collision
    if (key == 's' || key == 'S') {
      playerX -= sinf(playerAngle) * fSpeed * elapsedTime;
      playerY -= cosf(playerAngle) * fSpeed * elapsedTime;
      if (map[(int)playerX * mapWidth + (int)playerY] == '#') {
        playerX += sinf(playerAngle) * fSpeed * elapsedTime;
        playerY += cosf(playerAngle) * fSpeed * elapsedTime;
      }
    }

    // Clamp player position to prevent out-of-bounds
    playerX = max(0.1f, min((float)mapWidth - 0.1f, playerX));
    playerY = max(0.1f, min((float)mapHeight - 0.1f, playerY));

    EnvRenderer renderer = EnvRenderer(screenWidth, screenHeight, FOV, Depth);
    //vector<vector<double>> frameMatrix = renderer.renderEnv(map, mapWidth, mapHeight, playerX, playerY, playerAngle);
    Frame frameMatrix = renderer.renderEnv(map, mapWidth, mapHeight, playerX, playerY, playerAngle);
    drawer.draw(frameMatrix, elapsedTime);
    //drawer.ncursesDraw(frameMatrix, elapsedTime);
  }
  return 0;
}