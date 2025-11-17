#pragma once

#include "../objects/enemy.h"
#include "../objects/endpoint.h"
#include "../rendering/env_renderer.h"
#include <string>

class Map {
public:
  Map(FILE *map_file) {
    this->enemies = std::vector<Enemy>();
    this->loadMapFromFile(map_file); }

  ~Map() {}

  void loadMapFromFile(FILE *map_file);

  std::string getMap() { return this->map; }
  int getMapWidth() { return this->mapWidth; }
  int getMapHeight() { return this->mapHeight; }
  Color getWallColor() { return this->wallColor; }
  Color getBoundaryColor() { return this->boundaryColor; }
  float getInitPlayerX() { return this->initPlayerX; }
  float getInitPlayerY() { return this->initPlayerY; }
  float getInitPlayerAngle() { return this->initPlayerAngle; }
  std::vector<Enemy> getEnemies() { return this->enemies; }
  EndPoint getEndPoint() { return this->endPoint; }

private:
  std::string map;
  int mapWidth;
  int mapHeight;
  Color wallColor;
  Color boundaryColor;
  float initPlayerX;
  float initPlayerY;
  float initPlayerAngle;
  std::vector<Enemy> enemies;
  EndPoint endPoint;
};