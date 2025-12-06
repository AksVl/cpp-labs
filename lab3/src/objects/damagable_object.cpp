#include "damagable_object.h"
#include "game_object.h"
#include "projectile.h"

void DamagableObject::update(Context *context) {
  if (this->health <= 0) {
    context->removeObject(this);
  }
  updateDamageEffectTimer(context);
}

void DamagableObject::reactOnCollision(GameObject *object) {
  if (object->getType() == PROJECTILE) {
    Projectile *projectile = static_cast<Projectile *>(object);
    this->takeDamage(projectile->getDamage());
  }
}

void DamagableObject::takeDamage(int damage) {
  this->health -= damage;
  execDamageEffect();
}
