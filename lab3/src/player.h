#pragma once
#include "input/direct_keyboard.h"
#include "input/input_manager.h"
#include <string>
#include <vector>

class Player {
public:
  Player(float x, float y, float angle, float moveSpeed, float rotationSpeed) {
    this->x = x;
    this->y = y;
    this->angle = angle;
    this->moveSpeed = moveSpeed;
    this->rotationSpeed = rotationSpeed;
  }
  ~Player() {}

  void reactOnInput(std::vector<Input> inputs, std::string map, int mapWidth,
                    int mapHeight, float elapsedSec);
  // TODO: implement some kind of Context class so it is not needed to pass map
  // and mapWidth explicitly
  float getX() { return this->x; }
  float getY() { return this->y; }
  float getAngle() { return this->angle; }

private:
  float x;
  float y;
  float angle;
  float moveSpeed;
  float rotationSpeed;
};
