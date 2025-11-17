#pragma once
#define DEFAULT_RADIUS 0.5f

class EndPoint {

public:
//   EndPoint(float x, float y, float radius) {
//     this->x = x;
//     this->y = y;
//     this->radius = radius;
//   }

  EndPoint(float x, float y) {
    this->x = x;
    this->y = y;
    this->radius = DEFAULT_RADIUS;
  }

  EndPoint(){
    this->x = 0.0f;
    this->y = 0.0f;
    this->radius = DEFAULT_RADIUS;
  }

  ~EndPoint() {}

  float getX() { return this->x; }
  float getY() { return this->y; }
  float getRadius() { return this->radius; }

private:
  float x;
  float y;
  float radius;
};