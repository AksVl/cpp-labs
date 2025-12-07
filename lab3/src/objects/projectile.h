#pragma once

#include "context.h"
#include "damagable_object.h"
#include "game_object.h"

#define DEFAULT_PROJECTILE_RADIUS 0.05f
#define DEFAULT_PROJECTILE_HEIGHT 0.2f
#define DEFAULT_PROJECTILE_HEIGHT_OFFSET -0.15f

#define DEFAULT_PROJECTILE_SPEED 6.0f
#define DEFAULT_PROJECTILE_DAMAGE 20

#define DEFAUT_PROJECTILE_COLOR_R 220
#define DEFAULT_PROJECTILE_COLOR_G 150
#define DEFAULT_PROJECTILE_COLOR_B 0

class Projectile : public GameObject {
public:
  Projectile(float x, float y, float angle)
      : GameObject(PROJECTILE, x, y, angle, DEFAULT_PROJECTILE_RADIUS,
                   DEFAULT_PROJECTILE_HEIGHT, DEFAULT_PROJECTILE_HEIGHT_OFFSET,
                   true,
                   {DEFAUT_PROJECTILE_COLOR_R, DEFAULT_PROJECTILE_COLOR_G,
                    DEFAULT_PROJECTILE_COLOR_B}) {
    this->speed = DEFAULT_PROJECTILE_SPEED;
    this->damage = DEFAULT_PROJECTILE_DAMAGE;
  };

  Projectile(float x, float y, float angle, float radius, float height,
             float speed, int damage, Color color)
      : GameObject(PROJECTILE, x, y, angle, radius, height,
                   DEFAULT_PROJECTILE_HEIGHT_OFFSET, true, color) {
    this->speed = speed;
    this->damage = damage;
  };

  ~Projectile(){};

  void update(Context *context);

  int getDamage() { return this->damage; }

private:
  float speed;
  int damage;
};