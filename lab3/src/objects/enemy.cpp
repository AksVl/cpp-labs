#include "enemy.h"
#include "projectile.h"

using namespace std;

void Enemy::update(Context *context) {
  GameObject::update(context);
  DamagableObject::update(context);
  updateDamageEffect(context);
}

void Enemy::reactOnCollision(Context *context, GameObject *object) {
  if (object->getType() == PROJECTILE) {
    Projectile *projectile = static_cast<Projectile *>(object);
    this->takeDamage(projectile->getDamage());
  }
}

void Enemy::updateDamageEffect(Context *context) {
  if (this->damageEffectTimer < ENEMY_DAMAGED_EFFECT_DELAY) {
    this->damageEffectTimer += context->getElapsedSec();
  } else {
    this->color = {ENEMY_COLOR_R, ENEMY_COLOR_G, ENEMY_COLOR_B};
  }
}

void Enemy::execDamageEffect() {
  this->damageEffectTimer = 0.0f;
  this->color = {ENEMY_DAMAGED_COLOR_R, ENEMY_DAMAGED_COLOR_G,
                 ENEMY_DAMAGED_COLOR_B};
}

void Enemy::onDeath(Context *context) { context->fragCount++; }
