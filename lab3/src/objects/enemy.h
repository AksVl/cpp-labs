#pragma once

#include "context.h"
#include "game_object.h"

#define ENEMY_HEALTH 50
#define ENEMY_RADIUS 0.24f
#define ENEMY_HEIGHT 1.35f
#define ENEMY_HEIGHT_OFFSET -0.35f
#define ENEMY_MOVE_SPEED 5.0f
#define ENEMY_SIGHT_RADIUS 3.0f

class Enemy : public GameObject {
public:
  Enemy(float x, float y, float angle)
      : GameObject(ENEMY, x, y, angle, ENEMY_RADIUS, ENEMY_HEIGHT,
                   ENEMY_HEIGHT_OFFSET, true, {255, 0, 0}) {
    this->moveSpeed = ENEMY_MOVE_SPEED;
    this->health = ENEMY_HEALTH;
    this->sightRadius = ENEMY_SIGHT_RADIUS;
  }

  ~Enemy() {}

  int getHealth() const { return health; }

  void update(Context *context);

private:
  float moveSpeed;
  int health;
  float sightRadius;
};