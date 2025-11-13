#include "player.h"
#include <cmath>

void Player::reactOnInput(std::vector<Input> inputs, std::string map,
                          int mapWidth, float elapsedSec) {
  for (auto input : inputs) {
    if (input.isActive) {
      float currentMoveSpeed = this->moveSpeed * elapsedSec;
      float currentRotationSpeed = this->rotationSpeed * elapsedSec;
      switch (input.name) {
      case MOVE_FORWARD:
        this->x += sinf(this->angle) * currentMoveSpeed;
        this->y += cosf(this->angle) * currentMoveSpeed;
        if (map[(int)this->x * mapWidth + (int)this->y] == '#') {
          this->x -= sinf(this->angle) * currentMoveSpeed;
          this->y -= cosf(this->angle) * currentMoveSpeed;
        }
        break;
      case MOVE_BACKWARD:
        this->x -= sinf(this->angle) * currentMoveSpeed;
        this->y -= cosf(this->angle) * currentMoveSpeed;
        if (map[(int)this->x * mapWidth + (int)this->y] == '#') {
          this->x += sinf(this->angle) * currentMoveSpeed;
          this->y += cosf(this->angle) * currentMoveSpeed;
        }
        break;
      case TURN_LEFT:
        this->angle -= currentRotationSpeed;
        break;
      case TURN_RIGHT:
        this->angle += currentRotationSpeed;
      }
    }
  }
  this->x = std::max(0.5f, std::min(15.5f, this->x));
  this->y = std::max(0.5f, std::min(15.5f, this->y));
}