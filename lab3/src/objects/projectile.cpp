#include "projectile.h"

void Projectile::update(Context *context) {
  GameObject::update(context);
  if (!context->checkIfPositionAllowed(this->x, this->y)) {
    context->removeObject(this);
  }
  this->x += this->speed * sin(this->angle) * context->getElapsedSec();
  this->y += this->speed * cos(this->angle) * context->getElapsedSec();
}

void Projectile::reactOnCollision(Context *context, GameObject *object) {
  if (object->getType() == ENEMY || object->getType() == PLAYER) {
    context->removeObject(this);
  }
}