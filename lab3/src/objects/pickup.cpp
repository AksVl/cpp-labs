#include "pickup.h"

void Pickup::pickup(Context *context, Player *player) {}

void Pickup::reactOnCollision(Context *context, GameObject *object) {
  if (object->getType() == PLAYER) {
    Player *player = static_cast<Player *>(object);
    switch (this->type) {
    case HEALTH:
      player->takeHealth(this->amount);
      break;
    // case...:
    //   ...;
    //   break;
    default:
      break;
    }
    context->removeObject(this);
  }
}