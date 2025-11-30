#pragma once

#include "../rendering/color.h"

class Context;

typedef enum ObjectType { PLAYER, ENEMY, ENDPOINT } ObjectType;

class GameObject {
public:
  GameObject() {}

  GameObject(ObjectType type, float x, float y, float angle, float radius,
             bool visible, Color color) {
    this->type = type;
    this->x = x;
    this->y = y;
    this->angle = angle;
    this->radius = radius;
    this->visible = visible;
    this->color = color;
  }

  ~GameObject() {}

  ObjectType getType() { return this->type; }
  float getX() { return this->x; }
  float getY() { return this->y; }
  float getAngle() { return this->angle; }
  float getRadius() { return this->radius; }
  Color getColor() { return this->color; }

  void update(Context *context) {};

  GameObject getCollidingObject(Context *context);

protected:
  ObjectType type;
  float x;
  float y;
  float angle;
  float radius;
  bool visible;
  Color color;
};