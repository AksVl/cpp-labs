#include "projectile.h"

void Projectile::update(Context *context) {
  if (!context->checkIfPositionAllowed(this->x, this->y)) {
    context->removeObject(this);
  }
  this->x += this->speed * sin(this->angle) * context->getElapsedSec();
  this->y += this->speed * cos(this->angle) * context->getElapsedSec();
  for (auto &object : this->getCollidingObjects(context)) {
    object->reactOnCollision(this);
    // maybe move that to reactOnCollision and call it from Enemy colliding
    // instance
    if (object->getType() == ENEMY || object->getType() == PLAYER) {
      context->removeObject(this);
    }
  }
}

void Projectile::reactOnCollision(GameObject *object) {}