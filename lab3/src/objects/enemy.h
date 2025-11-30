// #pragma once

// //#include "../map/map.h"

// #define ENEMY_HEALTH 50
// #define ENEMY_RADIUS 0.24f
// #define ENEMY_MOVE_SPEED 5.0f
// #define ENEMY_SIGHT_RADIUS 3.0f


// class Enemy {
// public:
//   Enemy(float x, float y) {
//     this->x = x;
//     this->y = y;
//     this->radius = ENEMY_RADIUS;
//     this->moveSpeed = ENEMY_MOVE_SPEED;
//     this->health = ENEMY_HEALTH;
//     this->sightRadius = ENEMY_SIGHT_RADIUS;
//   }

//   Enemy(float x, float y, float radius, float moveSpeed, float health,
//         float sightRadius) {
//     this->x = x;
//     this->y = y;
//     this->radius = radius;
//     this->moveSpeed = moveSpeed;
//     this->health = health;
//     this->sightRadius = sightRadius;
//   }

//   ~Enemy() {}

//   float getX() const { return x; }
//   float getY() const { return y; }
//   float getRadius() const { return radius; }
//   int getHealth() const { return health; }

//   //void reactOnPlayer(float playerX, float playerY, Map& map, float elapsedSec);

// private:
//   float x;
//   float y;
//   float radius;
//   float moveSpeed;
//   int health;
//   float sightRadius;
// };