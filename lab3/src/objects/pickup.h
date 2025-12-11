#include "context.h"
#include "game_object.h"
#include "player.h"

#define PICKUP_RADIUS 0.15f
#define PICKUP_HEIGHT 0.45f
#define PICKUP_HEIGHT_OFFSET -0.8f

#define HEALTH_PICKUP_COLOR_R 0
#define HEALTH_PICKUP_COLOR_G 255
#define HEALTH_PICKUP_COLOR_B 0

#define HEALTH_PICKUP_AMOUNT 25

typedef enum PickupType { HEALTH } PickupType;

class Pickup : public GameObject {
public:
  Pickup(PickupType type, float x, float y)
      : GameObject(PICKUP, x, y, 0, PICKUP_RADIUS, PICKUP_HEIGHT,
                   PICKUP_HEIGHT_OFFSET, true, {0, 0, 0}) {
    this->type = type;
    switch (type) {
    case HEALTH:
      this->color = {HEALTH_PICKUP_COLOR_R, HEALTH_PICKUP_COLOR_G,
                     HEALTH_PICKUP_COLOR_B};
      this->amount = HEALTH_PICKUP_AMOUNT;
      break;
    }
  }

  ~Pickup() {}

  void reactOnCollision(Context *context, GameObject *object);

  void pickup(Context *context, Player *player);

private:
  PickupType type;
  int amount;
};