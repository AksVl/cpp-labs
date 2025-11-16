#pragma once

#define ENEMY_HEALTH 50
#define ENEMY_RADIUS 0.24f
#define ENEMY_HEIGHT 4.0f

class Enemy {
public:
  Enemy(float x, float y, float angle, float moveSpeed) {
    this->x = x;
    this->y = y;
    this->radius = ENEMY_RADIUS;
    this->height = ENEMY_HEIGHT;
    this->angle = angle;
    this->moveSpeed = moveSpeed;
    this->health = ENEMY_HEALTH;
  }

  ~Enemy() {}

  float getX() const { return x; }
  float getY() const { return y; }
  float getRadius() const { return radius; }
  float getHeight() const { return height; }
  int getHealth() const { return health; }

private:
  float x;
  float y;
  float radius;
  float height;
  float angle;
  float moveSpeed;
  int health;
};