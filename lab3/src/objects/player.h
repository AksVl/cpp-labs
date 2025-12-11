#pragma once

#include "damagable_object.h"
#include "game_object.h"

#include <string>
#include <vector>

#define MOVE_SPEED 4.0f
#define ROTATION_SPEED 2.0f
#define ROTATION_SPEED_MULTIPLIER 0.30f
#define PLAYER_RADIUS 0.3f
#define PLAYER_HEIGHT 2.0f
#define PLAYER_HEIGHT_OFFSET 0.0f
#define INIT_HEALTH 100
#define SHOOT_DELAY 0.5f

class Player : public DamagableObject {
public:
  Player(float x, float y, float angle)
      : DamagableObject(PLAYER, x, y, angle, PLAYER_RADIUS, PLAYER_HEIGHT,
                        PLAYER_HEIGHT_OFFSET, INIT_HEALTH, false, {0, 0, 0}) {
    this->moveSpeed = MOVE_SPEED;
    this->rotationSpeed = ROTATION_SPEED;
    this->rotationSpeedMultiplier = ROTATION_SPEED_MULTIPLIER;
    this->shootTimer = SHOOT_DELAY;
  }

  void update(Context *context);

  void reactOnCollision(Context *context, GameObject *object);

  void takeHealth(int amount);

private:
  float moveSpeed;
  float rotationSpeed;
  float rotationSpeedMultiplier;
  float shootTimer;

  void reactOnInput(Context *context);

  void moveForward(Context *context);
  void moveBackward(Context *context);
  void turnLeft(Context *context, bool isRotationSpeedMultiplied);
  void turnRight(Context *context, bool isRotationSpeedMultiplied);
  void turnSlower(Context *context);
  void shoot(Context *context);

  void execDamageEffect() {}
  void updateDamageEffect(Context *context) {}
  void onDeath(Context *context) {}
};
