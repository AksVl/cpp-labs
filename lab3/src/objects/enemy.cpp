#include "enemy.h"
#include "projectile.h"

using namespace std;

void Enemy::update(Context *context) {
  if (this->damageEffectTimer < ENEMY_DAMAGED_EFFECT_DELAY) {
    this->damageEffectTimer += context->getElapsedSec();
  } else {
    this->color = {ENEMY_COLOR_R, ENEMY_COLOR_G, ENEMY_COLOR_B};
  }
  if (this->health <= 0) {
    context->removeObject(this);
  }
  //   vector<GameObject *> collidingObjects =
  //   this->getCollidingObjects(context); for (auto collidingObject :
  //   collidingObjects) {
  //     this->reactOnCollision(collidingObject);
  //   }
}

void Enemy::reactOnCollision(GameObject *object) {
  if (object->getType() == PROJECTILE) {
    Projectile *projectile = static_cast<Projectile *>(object);
    this->takeDamage(projectile->getDamage());
  }
}

void Enemy::takeDamage(int damage) {
  this->damageEffectTimer = 0.0f;
  this->color = {ENEMY_DAMAGED_COLOR_R, ENEMY_DAMAGED_COLOR_G,
                 ENEMY_DAMAGED_COLOR_B};
  this->health -= damage;
}
