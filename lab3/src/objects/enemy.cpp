#include "enemy.h"
#include "projectile.h"

#define BEHAVIOR_TURNAROUND_ANGLE 1.0f
#define SPAWN_PROJECTILE_DELTA 0.45f

using namespace std;

void Enemy::update(Context *context) {
  GameObject::update(context);
  DamagableObject::update(context);
  updateDamageEffect(context);
  updateBehavior(context);
}

void Enemy::updateBehavior(Context *context) {
  if (this->attackTimer < ENEMY_ATTACK_DELAY) {
    this->attackTimer += context->getElapsedSec();
  }
  float newX =
      this->x + this->moveSpeed * sinf(this->angle) * context->getElapsedSec();
  float newY =
      this->y + this->moveSpeed * cosf(this->angle) * context->getElapsedSec();
  if (context->checkIfPositionAllowed(newX, newY)) {
    this->x = newX;
    this->y = newY;
  } else {
    this->angle += BEHAVIOR_TURNAROUND_ANGLE;
  }
  for (auto &object : context->getObjects()) {
    if (object->getType() == PLAYER) {
      if (this->attackTimer >= ENEMY_ATTACK_DELAY) {
        this->attackTimer = 0.0f;
        attackPlayer(context, object);
      }
    }
  }
}

void Enemy::attackPlayer(Context *context, unique_ptr<GameObject> &player) {
  float angleToPlayer =
      atan2f(player->getX() - this->x, player->getY() - this->y);
  this->shoot(context, angleToPlayer);
}

void Enemy::shoot(Context *context, float angleToPlayer) {
  float projectileX =
      this->x + (this->radius + SPAWN_PROJECTILE_DELTA) * sinf(angleToPlayer);
  float projectileY =
      this->y + (this->radius + SPAWN_PROJECTILE_DELTA) * cosf(angleToPlayer);
  std::unique_ptr<GameObject> projectile =
      std::make_unique<Projectile>(projectileX, projectileY, angleToPlayer);
  context->addObject(move(projectile));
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
