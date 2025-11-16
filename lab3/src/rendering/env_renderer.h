#pragma once

#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

typedef struct Frame{
  std::vector<std::vector<double>> valueMatrix;
  std::vector<std::vector<short>> redMatrix;
  std::vector<std::vector<short>> greenMatrix;
  std::vector<std::vector<short>> blueMatrix;
}Frame;

typedef struct Color{
  short R;
  short G;
  short B;
}Color;

class EnvRenderer {
private:
    int screenWidth;
    int screenHeight;
    float FOV;
    float viewDepth;
    Color wallColor;
    Color boundaryColor;
    Color enemyColor;
public:
  EnvRenderer(int screenWidth, int screenHeight, float fov, float viewDepth, Color wallColor, Color boundaryColor);
  ~EnvRenderer(){};
 // std::vector<std::vector<double>> renderEnv(const std::string &map, const int mapWidth, const int mapHeight,
//            const float playerX, const float playerY, const float playerAngle);
  Frame renderEnv(const std::string &map, const int mapWidth, const int mapHeight,
              const float playerX, const float playerY, const float playerAngle);
  Frame renderEnvDDA(const std::string &map, const int mapWidth, const int mapHeight,
              const float playerX, const float playerY, const float playerAngle);
};
