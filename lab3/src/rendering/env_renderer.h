#pragma once

#include "../map/raycaster.h"
#include "../objects/endpoint.h"
#include "../objects/enemy.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

typedef struct Frame {
  std::vector<std::vector<double>> valueMatrix;
  std::vector<std::vector<short>> redMatrix;
  std::vector<std::vector<short>> greenMatrix;
  std::vector<std::vector<short>> blueMatrix;
} Frame;

typedef struct Color {
  short R;
  short G;
  short B;
} Color;

class EnvRenderer {
private:
  int screenWidth;
  int screenHeight;
  float FOV;
  float viewDepth;
  Color wallColor;
  Color boundaryColor;
  Color enemyColor;
  Color endPointColor;

public:
  EnvRenderer(int screenWidth, int screenHeight, float fov, float viewDepth,
              Color wallColor, Color boundaryColor, Color enemyColor,
              Color endPointColor);

  ~EnvRenderer(){};
  // std::vector<std::vector<double>> renderEnv(const std::string &map, const
  // int mapWidth, const int mapHeight,
  //            const float playerX, const float playerY, const float
  //            playerAngle);
  Frame renderEnv(const std::string &map, const int mapWidth,
                  const int mapHeight, const float playerX, const float playerY,
                  const float playerAngle);

  Frame renderEnvDDA(const std::string &map, const int mapWidth,
                     const int mapHeight, const float playerX,
                     const float playerY, const float playerAngle);

  Frame renderAll(const std::string &map, const int mapWidth,
                  const int mapHeight, const float playerX, const float playerY,
                  const float playerAngle, std::vector<Enemy> &enemies,
                  EndPoint endPoint);
};
