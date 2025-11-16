#include "characters/enemy.h"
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

#define GAME_OVER_MESSAGE "GAME OVER"
#define PAUSED_MESSAGE "PAUSED"
#define HEALTH_IDICATION "HEALTH: "

#define FOV 3.14159f / 4.0f
#define DEPTH 16.0f
#define DELAY_BETWEEN_DRAWER_FRAMES 10000

#define PAUSED_INPUT_DELAY 0.2f

using namespace std;

void deathScreen(bool &running, InputManager &inputManager,
                 TerminalDrawer &drawer, const Frame &frameMatrix,
                 float elapsedSec, int screenWidth, int screenHeight) {
  string message = TerminalDrawer::getUIMessageScreen(screenWidth, screenHeight,
                                                      GAME_OVER_MESSAGE);
  UIwindow deathUi = {screenWidth, screenHeight, message};
  drawer.drawWithUI(frameMatrix, elapsedSec, deathUi);
  int spent = 0;
  while (running) {
    spent += 1;
    inputManager.updateInput();
    if (inputManager.checkForQuit()) {
      running = false;
      return;
    }
    usleep(16000);
    if (spent > 150) {
      running = false;
    }
  }
}

int main() {
  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);

  TerminalDrawer drawer(screenWidth, screenHeight, DELAY_BETWEEN_DRAWER_FRAMES);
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

  Color enemyColor = {255, 0, 0};

  EnvRenderer renderer(screenWidth, screenHeight, FOV, DEPTH,
                       map.getWallColor(), map.getBoundaryColor(), enemyColor);

  Player player(map.getInitPlayerX(), map.getInitPlayerY(),
                map.getInitPlayerAngle());

  float enemyMoveSpeed = 5.0f;
  Enemy enemy(9.0f, 15.0f, 0.0f, enemyMoveSpeed);

  vector<Enemy> enemies;
  enemies.push_back(enemy);

  InputManager inputManager;

  auto timeStamp1 = chrono::system_clock::now();
  int destinedLoopDuration = 1900;

  bool running = true;
  bool paused = false;
  float timeFromLastPauseInput = PAUSED_INPUT_DELAY + 1.0f;

  // main loop
  while (running) {
    // stuff to make time constant
    auto timeStamp2 = chrono::system_clock::now();
    chrono::duration<float> elapsedTime = timeStamp2 - timeStamp1;
    timeStamp1 = timeStamp2;
    float elapsedSec = elapsedTime.count();

    // rendering
    // Frame frameMatrix = renderer.render(
    //     map.getMap(), map.getMapWidth(), map.getMapHeight(), player.getX(),
    //     player.getY(), player.getAngle(), enemies);
    Frame frameMatrix = renderer.renderAll(map.getMap(), map.getMapWidth(),
                                          map.getMapHeight(), player.getX(),
                                          player.getY(), player.getAngle(),
                                          enemies);
    UIwindow ui;

    // input
    if (!paused) {
      player.updateState(inputManager.getInput(), map.getMap(),
                         map.getMapWidth(), map.getMapHeight(), elapsedSec);
      ui = {screenWidth, 1, HEALTH_IDICATION + to_string(player.getHealth())};

    } else {
      ui = {screenWidth, 1, PAUSED_MESSAGE};
    }

    if (timeFromLastPauseInput < PAUSED_INPUT_DELAY) {
      timeFromLastPauseInput += elapsedSec;
    }
    drawer.drawWithUI(frameMatrix, elapsedSec, ui);
    inputManager.updateInput();
    // pause
    if (inputManager.checkForPauseAndResume() &&
        timeFromLastPauseInput >= PAUSED_INPUT_DELAY) {
      paused = !paused;
      timeFromLastPauseInput = 0.0f;
    }

    if (inputManager.checkForQuit()) {
      running = false;
    }
    if (player.getHealth() <= 0) {
      deathScreen(running, inputManager, drawer, frameMatrix, elapsedSec,
                  screenWidth, screenHeight);
      running = false;
    }
    usleep(destinedLoopDuration - elapsedSec);
  }
  return 0;
}