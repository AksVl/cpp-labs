#pragma once

#include "input/direct_keyboard.h"
#include "input/input_manager.h"
#include <string>
#include <vector>

#define MOVE_SPEED 4.0f
#define ROTATION_SPEED 2.0f
#define ROTATION_SPEED_MULTIPLIER 0.3f
#define INIT_HEALTH 100

class Player {
public:
  Player(float x, float y, float angle) {
    this->x = x;
    this->y = y;
    this->angle = angle;
    this->moveSpeed = MOVE_SPEED;
    this->rotationSpeed = ROTATION_SPEED;
    this->rotationSpeedMultiplier = ROTATION_SPEED_MULTIPLIER;
    this->health = INIT_HEALTH;
  }
  ~Player() {}

  void updateState(std::vector<Input> inputs, std::string map, int mapWidth,
                   int mapHeight, float elapsedSec);

  void reactOnInput(std::vector<Input> inputs, std::string map, int mapWidth,
                    int mapHeight, float elapsedSec);
  // TODO: implement some kind of Context class so it is not needed to pass map
  // info explicitly

  float getX() { return this->x; }
  float getY() { return this->y; }
  float getAngle() { return this->angle; }
  int getHealth() { return this->health; }

private:
  float x;
  float y;
  float angle;
  float moveSpeed;
  float rotationSpeed;
  float rotationSpeedMultiplier;
  int health;
};
