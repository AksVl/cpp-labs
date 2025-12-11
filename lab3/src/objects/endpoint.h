#pragma once

#include "context.h"
#include "game_object.h"

#define ENDPOINT_RADIUS 0.5f
#define ENDPOINT_HEIGHT 2.0f
#define ENDPOINT_HEIGHT_OFFSET 0.0f

#define ENDPOINT_COLOR_R 100
#define ENDPOINT_COLOR_G 200
#define ENDPOINT_COLOR_B 100

class EndPoint : public GameObject {
public:
  EndPoint(float x, float y, float angle)
      : GameObject(ENDPOINT, x, y, angle, ENDPOINT_RADIUS, ENDPOINT_HEIGHT,
                   ENDPOINT_HEIGHT_OFFSET, true,
                   {ENDPOINT_COLOR_R, ENDPOINT_COLOR_G, ENDPOINT_COLOR_B}) {}

  void update(Context *context) { GameObject::update(context); }

  void reactOnCollision(Context context, GameObject *object) {}
};