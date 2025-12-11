#pragma once

#include "../objects/game_object.h"
#include "../rendering/color.h"
#include <string>
#include <vector>

typedef enum RayHitType { NONE, WALL, BOUNDARY, OBJECT } RayHitType;

typedef struct RaycastResult {
  RayHitType hitType;
  float finalDistance;
  GameObject *hitObject;
} RaycastResult;

typedef struct DoubleRayscastResult {
  RayHitType hitType;
  float distanceToMap;
  float distanceToObject;
  GameObject *hitObject = nullptr;
} DoubleRayscastResult;

typedef struct VectorRaycastResult {
  RayHitType hitType;
  float distanceToMap;
  std::vector<std::pair<GameObject *, float>> objectHits;
} VectorRaycastResult;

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

  RaycastResult castRayMapOnly(const float startX, const float startY,
                               const float rayAngle, const float viewDepth);

  RaycastResult castRay(const float startX, const float startY,
                        const float rayAngle, const float viewDepth,
                        std::vector<GameObject *> objects);

  DoubleRayscastResult castDoubleRay(const float startX, const float startY,
                                     const float rayAngle,
                                     const float viewDepth,
                                     const std::vector<GameObject *> objects);

  VectorRaycastResult castVectorRay(const float startX, const float startY,
                                    const float rayAngle, const float viewDepth,
                                    const std::vector<GameObject *> objects);

private:
  std::string map;
  int mapWidth;
  int mapHeight;
  Color wallColor;
  Color boundaryColor;
};