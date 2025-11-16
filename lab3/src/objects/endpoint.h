class EndPoint {

public:
  EndPoint(float x, float y, float radius) {
    this->x = x;
    this->y = y;
    this->radius = radius;
  }
  float getX() { return this->x; }
  float getY() { return this->y; }
  float getRadius() { return this->radius; }

private:
  float x;
  float y;
  float radius;
};