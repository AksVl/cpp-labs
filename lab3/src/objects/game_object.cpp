#include "game_object.h"
#include "context.h"

using namespace std;

GameObject::GameObject(ObjectType type, float x, float y, float angle,
                       float radius, float height, float heightOffset,
                       bool visible, Color color) {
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

void GameObject::update(Context *context) {
  for (auto &object : this->getCollidingObjects(context)) {
    this->reactOnCollision(context, object);
  }
}

vector<GameObject *> GameObject::getCollidingObjects(Context *context) {
  vector<GameObject *> collidingObjects;
  for (auto &object : context->getObjects()) {
    if (this->getType() != object->getType()) {
      if (object->getX() - object->getRadius() <
              this->getX() + this->getRadius() &&
          object->getX() + object->getRadius() >
              this->getX() - this->getRadius() &&
          object->getY() - object->getRadius() <
              this->getY() + this->getRadius() &&
          object->getY() + object->getRadius() >
              this->getY() - this->getRadius()) {
        collidingObjects.push_back(object.get());
      }
    }
  }
  return collidingObjects;
}
