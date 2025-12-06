#pragma once

#include "context.h"
#include "game_object.h"

#define PROJECTILE_RADIUS 0.05f
#define PROJECTILE_HEIGHT 0.2f
#define PROJECTILE_HEIGHT_OFFSET -0.15f

#define PROJECTILE_SPEED 10.0f
#define PROJECTILE_DAMAGE 20

#define PROJECTILE_COLOR_R 220
#define PROJECTILE_COLOR_G 150
#define PROJECTILE_COLOR_B 0

class Projectile : public GameObject {
public:
  Projectile(float x, float y, float angle)
      : GameObject(
            PROJECTILE, x, y, angle, PROJECTILE_RADIUS, PROJECTILE_HEIGHT,
            PROJECTILE_HEIGHT_OFFSET, true,
            {PROJECTILE_COLOR_R, PROJECTILE_COLOR_G, PROJECTILE_COLOR_B}) {
    this->speed = PROJECTILE_SPEED;
    this->damage = PROJECTILE_DAMAGE;
  };

  ~Projectile(){};

  void update(Context *context);

  int getDamage() { return this->damage; }

  void reactOnCollision(Context *context, GameObject *object);

private:
  float speed;
  int damage;
};