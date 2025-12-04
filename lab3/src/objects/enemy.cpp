#include "enemy.h"
#include "projectile.h"

using namespace std;

void Enemy::update(Context *context) {
  if (this->health <= 0) {
    context->removeObject(this);
  }
//   vector<GameObject *> collidingObjects = this->getCollidingObjects(context);
//   for (auto collidingObject : collidingObjects) {
//     this->reactOnCollision(collidingObject);
//   }
}

void Enemy::reactOnCollision(GameObject *object) {
  if (object->getType() == PROJECTILE) {
    Projectile *projectile = static_cast<Projectile *>(object);
    this->takeDamage(projectile->getDamage());
  }
}

void Enemy::takeDamage(int damage) { this->health -= damage; }
