#include "enemy.h"
#include "projectile.h"

using namespace std;

void Enemy::update(Context *context) {
  DamagableObject::update(context);
  if (this->damageEffectTimer < ENEMY_DAMAGED_EFFECT_DELAY) {
    this->damageEffectTimer += context->getElapsedSec();
  } else {
    this->color = {ENEMY_COLOR_R, ENEMY_COLOR_G, ENEMY_COLOR_B};
  }
  //   vector<GameObject *> collidingObjects =
  //   this->getCollidingObjects(context); for (auto collidingObject :
  //   collidingObjects) {
  //     this->reactOnCollision(collidingObject);
  //   }
}

void Enemy::execDamageEffect() {
  this->damageEffectTimer = 0.0f;
  this->color = {ENEMY_DAMAGED_COLOR_R, ENEMY_DAMAGED_COLOR_G,
                 ENEMY_DAMAGED_COLOR_B};
}
