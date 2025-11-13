#include "input/input_manager.h"
#include "player.h"
#include "rendering/env_renderer.h"
#include "rendering/terminal_drawer.h"
#include <algorithm>
#include <chrono>
#include <vector>
#include <cmath>
#include <iostream>

using namespace std;

int main() {
  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);
  screenHeight--;

  float FOV = 3.14159f / 4.0f;
  float Depth = 24.0f;

  EnvRenderer renderer(screenWidth, screenHeight, FOV, Depth);
  TerminalDrawer drawer(screenWidth, screenHeight, 16666);
  string gradient = " .-*:+=%@#";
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

  int mapWidth = 16;
  int mapHeight = 16;
  float initPlayerX = 8.0f;
  float initPlayerY = 8.0f;
  float initPlayerAngle = 0.0f;
  Player player(initPlayerX, initPlayerY, initPlayerAngle, 4.0f, 1.2f);
  
  InputManager inputManager;
  
  auto tp1 = chrono::system_clock::now();
  
  bool running = true;

  while (running) {
    //stuff to make time const
    auto tp2 = chrono::system_clock::now();
    chrono::duration<float> elapsedTime = tp2 - tp1;
    tp1 = tp2;
    float elapsedSec = elapsedTime.count();
    //input
    inputManager.updateInput();
    if(inputManager.checkForQuit()) {
      running = false;
    }
    player.reactOnInput(inputManager.getInput(), map, mapWidth, elapsedSec);
    //rendering
    Frame frameMatrix =
        renderer.renderEnv(map, 16, 16, player.getX(), player.getY(), player.getAngle());
    //drawing
    drawer.draw(frameMatrix, elapsedSec);

    usleep(1600);
  }

  return 0;
}