#pragma once

#include "../rendering/color.h"

class Context;

typedef enum ObjectType { PLAYER, ENEMY, ENDPOINT } ObjectType;

class GameObject {
public:
  GameObject() {}

  GameObject(ObjectType type, float x, float y, float angle, float radius,
             float height, float heightOffset, bool visible, Color color) {
    this->type = type;
    this->x = x;
    this->y = y;
    this->angle = angle;
    this->radius = radius;
    this->height = height;
    this->heightOffset = heightOffset;
    this->visible = visible;
    this->color = color;
  }

  virtual ~GameObject() {}

  // Delete copy constructor and assignment operator
  GameObject(const GameObject &) = delete;
  GameObject &operator=(const GameObject &) = delete;

  // Allow move if needed
  GameObject(GameObject &&) = default;
  GameObject &operator=(GameObject &&) = default;

  ObjectType getType() { return this->type; }
  float getX() { return this->x; }
  float getY() { return this->y; }
  float getAngle() { return this->angle; }
  float getRadius() { return this->radius; }
  float getHeight() { return this->height; }
  float getHeightOffset() { return this->heightOffset; }
  Color getColor() { return this->color; }

  virtual void update(Context *context) = 0;

  GameObject *getCollidingObject(Context *context);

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