#include "player.h"
#include "../context.h"

#include <cmath>

void Player::update(Context *context) {
  bool isRotationSpeedMultiplied = false;
  for (auto input : context->getInputManager().getInput()) {
    if (input.isActive) {
      float currentMoveSpeed = this->moveSpeed * context->getElapsedSec();
      float currentRotationSpeed =
          this->rotationSpeed * context->getElapsedSec();
      if (isRotationSpeedMultiplied) {
        currentRotationSpeed *= this->rotationSpeedMultiplier;
      }
      float newX = this->x;
      float newY = this->y;

      switch (input.name) {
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
        // if (newX >= 0 && newX < mapWidth && newY >= 0 && newY < mapHeight) {
        //   int mapX = (int)newX;
        //   int mapY = (int)newY;
        //   if (map[mapY * mapWidth + mapX] != '#') {
        //     this->x = newX;
        //     this->y = newY;
        //   }
        // }
      }
    }
  }
  // this->x = std::max(0.5f, std::min((float)mapWidth - 0.5f, this->x));
  // this->y = std::max(0.5f, std::min((float)mapHeight - 0.5f, this->y));
}
// void Player::updateState(std::vector<Input> inputs, std::string map,
//                          int mapWidth, int mapHeight, float
//                          context->getElapsedSec()) {
//   this->reactOnInput(inputs, map, mapWidth, mapHeight,
//   context->getElapsedSec()); if (this->health <= 0) {
//     this->health = 0;
//   }
// }

// void Player::reactOnInput(std::vector<Input> inputs, std::string map,
//                           int mapWidth, int mapHeight, float
//                           context->getElapsedSec())
//                           {
//   bool isRotationSpeedMultiplied = false;
//   for (auto input : inputs) {
//     if (input.isActive) {
//       float currentMoveSpeed = this->moveSpeed * context->getElapsedSec();
//       float currentRotationSpeed = this->rotationSpeed *
//       context->getElapsedSec(); if(isRotationSpeedMultiplied) {
//         currentRotationSpeed *= this->rotationSpeedMultiplier;
//       }
//       float newX = this->x;
//       float newY = this->y;

//       switch (input.name) {
//       case TURN_SLOWER:
//         isRotationSpeedMultiplied = true;
//       case MOVE_FORWARD:
//         newX = this->x + sinf(this->angle) * currentMoveSpeed;
//         newY = this->y + cosf(this->angle) * currentMoveSpeed;
//         break;
//       case MOVE_BACKWARD:
//         newX = this->x - sinf(this->angle) * currentMoveSpeed;
//         newY = this->y - cosf(this->angle) * currentMoveSpeed;
//         break;
//       case TURN_LEFT:
//         this->angle -= currentRotationSpeed;
//         break;
//       case TURN_RIGHT:
//         this->angle += currentRotationSpeed;
//       }
//       if (input.name == MOVE_FORWARD || input.name == MOVE_BACKWARD) {
//         if (newX >= 0 && newX < mapWidth && newY >= 0 && newY <
//         mapHeight) {
//           int mapX = (int)newX;
//           int mapY = (int)newY;
//           if (map[mapY * mapWidth + mapX] != '#') {
//             this->x = newX;
//             this->y = newY;
//           }
//         }
//       }
//     }
//   }
//   this->x = std::max(0.5f, std::min((float)mapWidth - 0.5f, this->x));
//   this->y = std::max(0.5f, std::min((float)mapHeight - 0.5f, this->y));
// }