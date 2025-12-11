#pragma once

#include "../rendering/color.h"
#include <memory>
#include <vector>

class Context;

typedef enum ObjectType {
  PLAYER,
  ENEMY,
  PROJECTILE,
  ENDPOINT,
  PICKUP
} ObjectType;

class GameObject {
public:
  GameObject() {}

  GameObject(ObjectType type, float x, float y, float angle, float radius,
             float height, float heightOffset, bool visible, Color color);

  virtual ~GameObject() {}

  ObjectType getType() { return this->type; }
  float getX() { return this->x; }
  float getY() { return this->y; }
  float getAngle() { return this->angle; }
  float getRadius() { return this->radius; }
  float getHeight() { return this->height; }
  float getHeightOffset() { return this->heightOffset; }
  Color getColor() { return this->color; }

  virtual void update(Context *context);

  std::vector<GameObject *> getCollidingObjects(Context *context);

  virtual void reactOnCollision(Context *context, GameObject *object) {};

protected:
  ObjectType type;
  float x;
  float y;
  float angle;
  float radius;
  float height;
  float heightOffset;
  bool visible;
  Color color;
};