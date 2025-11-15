#include "input/input_manager.h"
#include "player.h"
#include "rendering/env_renderer.h"
#include "rendering/terminal_drawer.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);
  screenHeight--;

  float FOV = 3.14159f / 4.0f;
  float Depth = 26.0f;

  TerminalDrawer drawer(screenWidth, screenHeight, 16666);
  string gradient = " .-:*+=%#@";
  //string gradient = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
  //string gradient = " .,:;xX&@";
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
  map += "####..##########";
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
  int mapHeight = 30;
  int mapWidth = 16;
  Color wallColor = {0, 0, 200};
  Color boundaryColor = {200, 200, 200};

  EnvRenderer renderer(screenWidth, screenHeight, FOV, Depth, wallColor,
                       boundaryColor);

  float initPlayerX = 8.0f;
  float initPlayerY = 8.0f;
  float initPlayerAngle = 1.5f;

  float moveSpeed = 3.0f;
  float rotationSpeed = 0.85f;
  Player player(initPlayerX, initPlayerY, initPlayerAngle, moveSpeed,
                rotationSpeed);

  InputManager inputManager;

  auto tp1 = chrono::system_clock::now();

  bool running = true;

  while (running) {
    // stuff to make time constant
    auto tp2 = chrono::system_clock::now();
    chrono::duration<float> elapsedTime = tp2 - tp1;
    tp1 = tp2;
    float elapsedSec = elapsedTime.count();
    // input
    inputManager.updateInput();
    if (inputManager.checkForQuit()) {
      running = false;
    }
    player.reactOnInput(inputManager.getInput(), map, mapWidth, mapHeight,
                        elapsedSec);
    // rendering
    Frame frameMatrix =
        renderer.renderEnvDDA(map, mapWidth, mapHeight, player.getX(),
                           player.getY(), player.getAngle());
    // drawing
    drawer.draw(frameMatrix, elapsedSec);

    usleep(1600);
  }

  return 0;
}