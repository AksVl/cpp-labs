#include "player.h"
#include "../context.h"
#include "projectile.h"

#include <cmath>

#define SPAWN_PROJECTILE_DELTA 0.45f

void Player::update(Context *context) {
  GameObject::update(context);
  DamagableObject::update(context);
  this->reactOnInput(context);
}

void Player::reactOnInput(Context *context) {
  bool isRotationSpeedMultiplied = false;
  bool allowShoot = true;
  if (this->shootTimer < SHOOT_DELAY) {
    this->shootTimer += context->getElapsedSec();
    allowShoot = false;
  }
  for (auto input : context->getInputManager().getInput()) {
    if (input.isActive) {
      switch (input.name) {
      case SHOOT:
        if (allowShoot) {
          this->shoot(context);
          this->shootTimer = 0;
        }
        break;
      case TURN_SLOWER:
        isRotationSpeedMultiplied = true;
        break;
      case MOVE_FORWARD:
        this->moveForward(context);
        break;
      case MOVE_BACKWARD:
        this->moveBackward(context);
        break;
      case TURN_LEFT:
        this->turnLeft(context, isRotationSpeedMultiplied);
        break;
      case TURN_RIGHT:
        this->turnRight(context, isRotationSpeedMultiplied);
        break;
      }
    }
  }
}

void Player::moveForward(Context *context) {
  float currentMoveSpeed = this->moveSpeed * context->getElapsedSec();
  float newX = this->x + sinf(this->angle) * currentMoveSpeed;
  float newY = this->y + cosf(this->angle) * currentMoveSpeed;
  if (context->checkIfPositionAllowed(newX, newY)) {
    this->x = newX;
    this->y = newY;
  }
}

void Player::moveBackward(Context *context) {
  float currentMoveSpeed = this->moveSpeed * context->getElapsedSec();
  float newX = this->x - sinf(this->angle) * currentMoveSpeed;
  float newY = this->y - cosf(this->angle) * currentMoveSpeed;
  if (context->checkIfPositionAllowed(newX, newY)) {
    this->x = newX;
    this->y = newY;
  }
}

void Player::turnLeft(Context *context, bool isRotationSpeedMultiplied) {
  float currentRotationSpeed = this->rotationSpeed * context->getElapsedSec();
  this->angle -= isRotationSpeedMultiplied
                     ? currentRotationSpeed * rotationSpeedMultiplier
                     : currentRotationSpeed;
}

void Player::turnRight(Context *context, bool isRotationSpeedMultiplied) {
  float currentRotationSpeed = this->rotationSpeed * context->getElapsedSec();
  this->angle += isRotationSpeedMultiplied
                     ? currentRotationSpeed * rotationSpeedMultiplier
                     : currentRotationSpeed;
}

void Player::shoot(Context *context) {
  float projectileX =
      this->x + (this->radius + SPAWN_PROJECTILE_DELTA) * sinf(this->angle);
  float projectileY =
      this->y + (this->radius + SPAWN_PROJECTILE_DELTA) * cosf(this->angle);
  Color color = {255, 160, 0};
  std::unique_ptr<GameObject> projectile = std::make_unique<Projectile>(
      projectileX, projectileY, this->angle, 0.05f, 0.2f, 25.0f, 25, color);
  context->addObject(move(projectile));
}

void Player::takeHealth(int amount) {
  this->health += amount;
  if (this->health > INIT_HEALTH) {
    this->health = INIT_HEALTH;
  }
}

void Player::reactOnCollision(Context *context, GameObject *object) {
  DamagableObject::reactOnCollision(context, object);
  if (object->getType() == ENDPOINT) {
    context->endGame();
  }
}