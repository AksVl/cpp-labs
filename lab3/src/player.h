#pragma once
#include "input/direct_keyboard.h"
#include "input/input_manager.h"
#include <string>
#include <vector>

class Player {
public:
  Player(float x, float y, float angle, float moveSpeed, float rotationSpeed,
         float rotationSpeedMultiplier) {
    this->x = x;
    this->y = y;
    this->angle = angle;
    this->moveSpeed = moveSpeed;
    this->rotationSpeed = rotationSpeed;
    this->rotationSpeedMultiplier = rotationSpeedMultiplier;
    this->health = 100;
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
