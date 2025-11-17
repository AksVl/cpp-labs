#include "map.h"
#include <cstdio>
#include <cstring>
#include <string>

void Map::loadMapFromFile(FILE *map_file) {
  char line[256];
  fgets(line, sizeof(line), map_file);
  sscanf(line, "width:%d", &(this->mapWidth));
  fgets(line, sizeof(line), map_file);
  sscanf(line, "height:%d", &(this->mapHeight));
  (this->map).clear();
  for (int i = 0; i < this->mapHeight; i++) {
    fgets(line, sizeof(line), map_file);
    line[strcspn(line, "\n")] = 0;
    (this->map) += line;
  }
  fgets(line, sizeof(line), map_file);
  short r, g, b;
  sscanf(line, "wallColor: %hd %hd %hd", &r, &g, &b);
  this->wallColor = {r, g, b};
  fgets(line, sizeof(line), map_file);
  sscanf(line, "boundaryColor: %hd %hd %hd", &r, &g, &b);
  this->boundaryColor = {r, g, b};
  fgets(line, sizeof(line), map_file);
  sscanf(line, "playerInits: %f %f %f", &(this->initPlayerX),
         &(this->initPlayerY), &(this->initPlayerAngle));
  int enemiesCount;
  fgets(line, sizeof(line), map_file);
  sscanf(line, "enemiesCount: %d", &enemiesCount);
  for (int i = 0; i < enemiesCount; i++) {
    fgets(line, sizeof(line), map_file);
    float x, y;
    sscanf(line, "%f %f", &x, &y);
    this->enemies.push_back({x, y});
  }
  float x, y;
  fgets(line, sizeof(line), map_file);
  sscanf(line, "endPoint: %f %f", &x, &y);
  this->endPoint = EndPoint(x, y);
}
