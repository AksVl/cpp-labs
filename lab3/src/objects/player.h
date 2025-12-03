#pragma once

#include "game_object.h"

#include <string>
#include <vector>

#define MOVE_SPEED 4.0f
#define ROTATION_SPEED 2.0f
#define ROTATION_SPEED_MULTIPLIER 0.50f
#define PLAYER_RADIUS 0.5f
#define PLAYER_HEIGHT 2.0f
#define PLAYER_HEIGHT_OFFSET 0.0f
#define INIT_HEALTH 100

class Player : public GameObject {
public:
  Player(float x, float y, float angle)
      : GameObject(PLAYER, x, y, angle, PLAYER_RADIUS, PLAYER_HEIGHT,
                   PLAYER_HEIGHT_OFFSET, false, {0, 0, 0}) {
    this->moveSpeed = MOVE_SPEED;
    this->rotationSpeed = ROTATION_SPEED;
    this->rotationSpeedMultiplier = ROTATION_SPEED_MULTIPLIER;
    this->health = INIT_HEALTH;
  }

  // Delete copy constructor/assignment
  Player(const Player &) = delete;
  Player &operator=(const Player &) = delete;

  // Allow move
  Player(Player &&) = default;
  Player &operator=(Player &&) = default;

  int getHealth() { return this->health; }

  void update(Context *context);

private:
  float moveSpeed;
  float rotationSpeed;
  float rotationSpeedMultiplier;
  int health;
};
