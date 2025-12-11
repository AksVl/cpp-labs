#pragma once
#include "context.h"
#include "game_object.h"

class DamagableObject : public GameObject {
public:
  DamagableObject(ObjectType type, float x, float y, float angle, float radius,
                  float height, float heightOffset, int health, bool visible,
                  Color color)
      : GameObject(type, x, y, angle, radius, height, heightOffset, visible,
                   color) {
    this->health = health;
  }

  void update(Context *context);

  void reactOnCollision(Context *context, GameObject *object);

  int getHealth() const { return this->health; }

protected:
  int health;
  void takeDamage(int damage);
  virtual void execDamageEffect() = 0;
  virtual void updateDamageEffect(Context *context) = 0;
  virtual void onDeath(Context *context) = 0;
};