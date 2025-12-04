#include "player.h"
#include "../context.h"
#include "projectile.h"

#include <cmath>

#define SPAWN_PROJECTILE_DELTA 0.25f

void Player::update(Context *context) {
  if (this->health <= 0) {
    context->removeObject(this);
  }
  bool isRotationSpeedMultiplied = false;
  bool allowShoot = true;
  if (this->shootTimer < SHOOT_DELAY) {
    this->shootTimer += context->getElapsedSec();
    allowShoot = false;
  }
  for (auto input : context->getInputManager().getInput()) {
    if (input.isActive) {
      float currentMoveSpeed = this->moveSpeed * context->getElapsedSec();
      float currentRotationSpeed =
          this->rotationSpeed * context->getElapsedSec();
      float newX = this->x;
      float newY = this->y;

      switch (input.name) {
      case SHOOT:
        if (allowShoot) {
          // std::cout << "SHOOT" << std::endl;
          this->shoot(context);
          this->shootTimer = 0;
        }
        break;
      case TURN_SLOWER:
        isRotationSpeedMultiplied = true;
        break;
      case MOVE_FORWARD:
        // std::cout << "MOVE_FORWARD" << std::endl;
        newX = this->x + sinf(this->angle) * currentMoveSpeed;
        newY = this->y + cosf(this->angle) * currentMoveSpeed;
        break;
      case MOVE_BACKWARD:
        // std::cout << "MOVE_BACKWARD" << std::endl;
        newX = this->x - sinf(this->angle) * currentMoveSpeed;
        newY = this->y - cosf(this->angle) * currentMoveSpeed;
        break;
      case TURN_LEFT:
        this->angle -= isRotationSpeedMultiplied
                           ? currentRotationSpeed * rotationSpeedMultiplier
                           : currentRotationSpeed;
        break;
      case TURN_RIGHT:
        this->angle += isRotationSpeedMultiplied
                           ? currentRotationSpeed * rotationSpeedMultiplier
                           : currentRotationSpeed;
        break;
      }
      if (input.name == MOVE_FORWARD || input.name == MOVE_BACKWARD) {
        if (context->checkIfPositionAllowed(newX, newY)) {
          this->x = newX;
          this->y = newY;
        }
      }
    }
  }
}

void Player::reactOnCollision(GameObject *object) {
  if (object->getType() == PROJECTILE) {
    Projectile *projectile = static_cast<Projectile *>(object);
    this->takeDamage(projectile->getDamage());
  }
}

void Player::takeDamage(int damage) {
  this->health -= damage;
  if (this->health < 0) {
    this->health = 0;
  }
}

void Player::shoot(Context *context) {
  float projectileX =
      this->x + (this->radius + SPAWN_PROJECTILE_DELTA) * sinf(this->angle);
  float projectileY =
      this->y + (this->radius + SPAWN_PROJECTILE_DELTA) * cosf(this->angle);
  std::unique_ptr<GameObject> projectile =
      std::make_unique<Projectile>(projectileX, projectileY, this->angle);
  context->addObject(move(projectile));
}
