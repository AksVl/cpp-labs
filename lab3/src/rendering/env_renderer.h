#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

class EnvRenderer {
private:
    int screenWidth;
    int screenHeight;
    float FOV;
    float viewDepth;
public:
  EnvRenderer(int screenWidth, int screenHeight, float fov, float viewDepth);
  ~EnvRenderer(){};
  std::vector<std::vector<double>> render(const std::string &map, const int mapWidth, const int mapHeight,
              const float playerX, const float playerY, const float playerAngle);
};
