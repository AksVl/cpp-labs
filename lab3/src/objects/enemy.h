#pragma once

#include "context.h"
#include "damagable_object.h"
#include "game_object.h"

#define ENEMY_HEALTH 50
#define ENEMY_RADIUS 0.24f
#define ENEMY_HEIGHT 1.40f
#define ENEMY_HEIGHT_OFFSET -0.35f
#define ENEMY_MOVE_SPEED 2.5f
#define ENEMY_SIGHT_RADIUS 3.0f

#define ENEMY_COLOR_R 255
#define ENEMY_COLOR_G 0
#define ENEMY_COLOR_B 0

#define ENEMY_DAMAGED_COLOR_R 255
#define ENEMY_DAMAGED_COLOR_G 255
#define ENEMY_DAMAGED_COLOR_B 255
#define ENEMY_DAMAGED_EFFECT_DELAY 0.5f

#define ENEMY_PROJECTILE_RADIUS 0.05f
#define ENEMY_PROJECTILE_HEIGHT 0.2f
#define ENEMY_PROJECTILE_HEIGHT_OFFSET -0.15f

#define ENEMY_PROJECTILE_SPEED 6.0f
#define ENEMY_PROJECTILE_DAMAGE 20

#define ENEMY_PROJECTILE_COLOR_R 220
#define ENEMY_PROJECTILE_COLOR_G 150
#define ENEMY_PROJECTILE_COLOR_B 0

#define ENEMY_ATTACK_DELAY 3.0f

class Enemy : public DamagableObject {
public:
  Enemy(float x, float y, float angle)
      : DamagableObject(ENEMY, x, y, angle, ENEMY_RADIUS, ENEMY_HEIGHT,
                        ENEMY_HEIGHT_OFFSET, ENEMY_HEALTH, true,
                        {ENEMY_COLOR_R, ENEMY_COLOR_G, ENEMY_COLOR_B}) {
    this->moveSpeed = ENEMY_MOVE_SPEED;
  }

  ~Enemy() {}

  void update(Context *context);

  void execDamageEffect();

  void updateDamageEffect(Context *context);

  void onDeath(Context *context);

  void updateBehavior(Context *context);

private:
  float moveSpeed;
  float damageEffectTimer = 0.0f;
  float attackTimer = 0.0f;
  void attackPlayer(Context *context, std::unique_ptr<GameObject> &player);
  void shoot(Context *context, float angleToPlayer);
};