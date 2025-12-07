#pragma once
#include "input/input_manager.h"
#include "map/map.h"
#include "objects/game_object.h"
#include "rendering/env_renderer.h"
#include "rendering/terminal_drawer.h"

#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

#define GAME_OVER_MESSAGE "DEAD"
#define WIN_MESSAGE "ESCAPED"
#define PAUSED_MESSAGE "PAUSED"
#define HEALTH_IDICATION "HEALTH: "

#define FOV 3.14159f / 4.0f
#define DEPTH 16.0f
#define DELAY_BETWEEN_DRAWER_FRAMES 10000

#define PAUSE_INPUT_DELAY 0.2f

typedef enum RunningState { RUNNING = 0, NOT_RUNNING = 1 } RunningState;

class Context {
public:
  int fragCount;
  float totalTime;

  Context(std::string map_file_name);

  void loadContext(std::string map_file_name);

  Context(std::string map_file_name, EnvRenderer envRenderer,
          TerminalDrawer terminalDrawer, InputManager inputManager) {
    this->envRenderer = envRenderer;
    this->terminalDrawer = terminalDrawer;
    this->inputManager = inputManager;
    this->map = readMapFromFile(map_file_name);
    this->objects = readObjectsFromFile(map_file_name);
    this->isPaused = false;
    this->hasEnded = false;
    this->restarted = false;
    this->timepoint = std::chrono::high_resolution_clock::now();
    this->elapsedSec = 0.0f;
    this->fragCount = 0;
    this->totalTime = 0.0f;
  }
  ~Context();

  RunningState update();

  bool checkIfPositionAllowed(float x, float y);

  void addObject(std::unique_ptr<GameObject> object);

  void removeObject(GameObject *object);

  std::vector<std::unique_ptr<GameObject>>
  readObjectsFromFile(std::string map_file_name);

  Map readMapFromFile(std::string map_file_name);

  void endGame();

  EnvRenderer &getEnvRenderer() { return this->envRenderer; }

  TerminalDrawer &getTerminalDrawer() { return this->terminalDrawer; }

  InputManager &getInputManager() { return this->inputManager; }

  Map getMap() { return this->map; }

  std::vector<std::unique_ptr<GameObject>> &getObjects() {
    return this->objects;
  }
  bool getIsPaused() { return this->isPaused; }

  bool ifRestarted() { return this->restarted; }

  std::chrono::high_resolution_clock::time_point getTimepoint() {
    return this->timepoint;
  }
  float getElapsedSec() { return this->elapsedSec; }

private:
  EnvRenderer envRenderer;
  TerminalDrawer terminalDrawer;
  InputManager inputManager;
  Map map;
  std::vector<std::unique_ptr<GameObject>> objects;
  std::vector<std::unique_ptr<GameObject>> addedObjectsBuffer;
  std::vector<GameObject *> removedObjectsBuffer;
  bool isPaused;
  bool hasEnded;
  bool restarted;
  std::chrono::high_resolution_clock::time_point timepoint;
  float elapsedSec;

  void applyObjectBuffers();
};