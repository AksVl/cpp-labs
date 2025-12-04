#pragma once

#include "context.h"
#include "game_object.h"

#define ENEMY_HEALTH 50
#define ENEMY_RADIUS 0.24f
#define ENEMY_HEIGHT 1.40f
#define ENEMY_HEIGHT_OFFSET -0.35f
#define ENEMY_MOVE_SPEED 5.0f
#define ENEMY_SIGHT_RADIUS 3.0f

#define ENEMY_COLOR_R 255
#define ENEMY_COLOR_G 0
#define ENEMY_COLOR_B 0

#define ENEMY_DAMAGED_COLOR_R 255
#define ENEMY_DAMAGED_COLOR_G 255
#define ENEMY_DAMAGED_COLOR_B 255
#define ENEMY_DAMAGED_EFFECT_DELAY 0.1f

class Enemy : public GameObject {
public:
  Enemy(float x, float y, float angle)
      : GameObject(ENEMY, x, y, angle, ENEMY_RADIUS, ENEMY_HEIGHT,
                   ENEMY_HEIGHT_OFFSET, true,
                   {ENEMY_COLOR_R, ENEMY_COLOR_G, ENEMY_COLOR_B}) {
    this->moveSpeed = ENEMY_MOVE_SPEED;
    this->health = ENEMY_HEALTH;
    this->sightRadius = ENEMY_SIGHT_RADIUS;
  }

  ~Enemy() {}

  int getHealth() const { return health; }

  void update(Context *context);

  void reactOnCollision(GameObject *object);

private:
  float moveSpeed;
  int health;
  float sightRadius;
  float damageEffectTimer = 0.0f;
  void takeDamage(int damage);
};