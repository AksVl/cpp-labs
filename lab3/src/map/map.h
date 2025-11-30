#pragma once

#include "../rendering/color.h"
#include <string>

typedef struct RaycastResult {
  bool hit;
  bool boundary;
  float finalDistance;
} RaycastResult;

class Map {
public:
  Map(std::string map, int mapWidth, int mapHeight, Color wallColor,
      Color boundaryColor) {
    this->map = map;
    this->mapWidth = mapWidth;
    this->mapHeight = mapHeight;
    this->wallColor = wallColor;
    this->boundaryColor = boundaryColor;
  }

  Map() {}

  ~Map() {}

  std::string getMap() { return this->map; }
  int getMapWidth() { return this->mapWidth; }
  int getMapHeight() { return this->mapHeight; }
  Color getWallColor() { return this->wallColor; }
  Color getBoundaryColor() { return this->boundaryColor; }

  bool checkIfPositionIsWall(float x, float y);

  RaycastResult castRay(const float startX, const float startY,
                        const float rayAngle, const float viewDepth);

private:
  std::string map;
  int mapWidth;
  int mapHeight;
  Color wallColor;
  Color boundaryColor;
};