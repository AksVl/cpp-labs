#pragma once

#define ENEMY_HEALTH 50
#define ENEMY_RADIUS 0.24f
#define ENEMY_MOVE_SPEED 5.0f

class Enemy {
public:
  Enemy(float x, float y, float angle) {
    this->x = x;
    this->y = y;
    this->radius = ENEMY_RADIUS;
    this->angle = angle;
    this->moveSpeed = ENEMY_MOVE_SPEED;
    this->health = ENEMY_HEALTH;
  }

  Enemy(float x, float y, float radius, float angle, float moveSpeed, float health) {
    this->x = x;
    this->y = y;
    this->radius = radius;
    this->angle = angle;
    this->moveSpeed = moveSpeed;
    this->health = health;
  }

  ~Enemy() {}

  float getX() const { return x; }
  float getY() const { return y; }
  float getRadius() const { return radius; }
  int getHealth() const { return health; }

private:
  float x;
  float y;
  float radius;
  float angle;
  float moveSpeed;
  int health;
};