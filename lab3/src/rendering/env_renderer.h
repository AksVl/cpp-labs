#pragma once

#include "../map/map.h"
#include "../objects/game_object.h"
#include "color.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

typedef struct Frame {
  std::vector<std::vector<double>> valueMatrix;
  std::vector<std::vector<short>> redMatrix;
  std::vector<std::vector<short>> greenMatrix;
  std::vector<std::vector<short>> blueMatrix;
} Frame;

class EnvRenderer {
private:
  int screenWidth;
  int screenHeight;
  float FOV;
  float viewDepth;

public:
  EnvRenderer(int screenWidth, int screenHeight, float fov, float viewDepth);
  EnvRenderer(){};
  ~EnvRenderer(){};
  Frame render(float viewX, float viewY, float viewAngle, Map map,
               std::vector<GameObject*> objects);
};
