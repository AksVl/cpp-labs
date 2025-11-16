#include "characters/player.h"
#include "input/input_manager.h"
#include "map/map.h"
#include "rendering/env_renderer.h"
#include "rendering/terminal_drawer.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

#define PAUSE_MSG
#define RESUMING_MSG

using namespace std;

int main() {
  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);

  float FOV = 3.14159f / 4.0f;
  float Depth = 16.0f;
  int delayBetweenFrames = 10000;
  TerminalDrawer drawer(screenWidth, screenHeight, delayBetweenFrames);
  string gradient = " .-:*+=%#@";
  // string gradient = "
  // `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
  // string gradient = " .,:;xX&@";
  drawer.SetGradient(gradient);
  drawer.SetUIColor({255, 255, 255});

  // load map
  FILE *map_file = fopen("./mapfile.txt", "r");
  Map map = Map(map_file);
  fclose(map_file);

  EnvRenderer renderer(screenWidth, screenHeight, FOV, Depth,
                       map.getWallColor(), map.getBoundaryColor());

  float moveSpeed = 4.0f;
  float rotationSpeed = 2.0f;
  float rotationSpeedMultiplier = 0.3f;
  Player player(map.getInitPlayerX(), map.getInitPlayerY(),
                map.getInitPlayerAngle(), moveSpeed, rotationSpeed,
                rotationSpeedMultiplier);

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
    player.updateState(inputManager.getInput(), map.getMap(), map.getMapWidth(),
                       map.getMapHeight(), elapsedSec);
    // rendering
    Frame frameMatrix = renderer.renderEnvDDA(map.getMap(), map.getMapWidth(),
                                              map.getMapHeight(), player.getX(),
                                              player.getY(), player.getAngle());

    inputManager.updateInput();

    // pause
    if (inputManager.checkForPauseAndResume()) {
      UIwindow ui = {screenWidth, 1, "PAUSED"};
      drawer.drawWithUI(frameMatrix, elapsedSec, ui);
      usleep(300000);
      while (running) {
        inputManager.updateInput();
        if (inputManager.checkForQuit()) {
          running = false;
        }
        if (inputManager.checkForPauseAndResume()) {
          UIwindow ui = {screenWidth, 1, "RESUMING..."};
          drawer.drawWithUI(frameMatrix, elapsedSec, ui);
          usleep(300000);
          break;
        }
        usleep(16000);
      }
    }

    if (inputManager.checkForQuit()) {
      running = false;
    }
    UIwindow ui = {screenWidth, 1, "HEALTH: " + to_string(player.getHealth())};
    drawer.drawWithUI(frameMatrix, elapsedSec, ui);
    usleep(1600);
  }
  return 0;
}