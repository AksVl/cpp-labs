#pragma once

#include "game_object.h"
#include <string>
#include <vector>

#define MOVE_SPEED 4.0f
#define ROTATION_SPEED 2.0f
#define ROTATION_SPEED_MULTIPLIER 0.3f
#define INIT_HEALTH 100

class Player : public GameObject {
public:
  Player(float x, float y, float angle, float radius, Color color)
      : GameObject(PLAYER, x, y, angle, radius, color) {
    this->moveSpeed(MOVE_SPEED);
    this->rotationSpeed(ROTATION_SPEED);
    this->rotationSpeedMultiplier(ROTATION_SPEED_MULTIPLIER);
    this->health(INIT_HEALTH);
  }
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
