#include "map.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <math.h>
#include <string>
#include <vector>

using namespace std;

bool Map::checkIfPositionIsWall(float x, float y) {
  return (this->map)[(int)y * this->mapWidth + (int)x] != '#';
}

RaycastResult Map::castRay(const float startX, const float startY,
                           const float rayAngle, const float viewDepth) {
  const float epsilon = 0.0001f;
  float rayDirX = sinf(rayAngle);
  float rayDirY = cosf(rayAngle);

  int mapX = (int)startX;
  int mapY = (int)startY;

  float sideDistX;
  float sideDistY;

  float deltaDistX = (fabs(rayDirX) < epsilon) ? 1e30 : fabs(1 / rayDirX);
  float deltaDistY = (fabs(rayDirY) < epsilon) ? 1e30 : fabs(1 / rayDirY);

  int stepX;
  int stepY;

  int hit = 0;
  int side;
  bool boundary = false;
  float hitDistance = viewDepth;

  if (rayDirX < 0) {
    stepX = -1;
    sideDistX = (startX - mapX) * deltaDistX;
  } else {
    stepX = 1;
    sideDistX = (mapX + 1.0f - startX) * deltaDistX;
  }
  if (rayDirY < 0) {
    stepY = -1;
    sideDistY = (startY - mapY) * deltaDistY;
  } else {
    stepY = 1;
    sideDistY = (mapY + 1.0f - startY) * deltaDistY;
  }

  int maxSteps = (this->mapWidth + this->mapHeight) * 2;
  int steps = 0;

  while (hit == 0 && steps < maxSteps) {
    steps++;

    if (sideDistX < sideDistY) {
      sideDistX += deltaDistX;
      mapX += stepX;
      side = 0;
    } else {
      sideDistY += deltaDistY;
      mapY += stepY;
      side = 1;
    }

    // Check for wall hits
    if (mapX < 0 || mapX >= this->mapWidth || mapY < 0 ||
        mapY >= this->mapHeight) {
      hit = 1;
      hitDistance = viewDepth;
    } else if (this->map[mapY * this->mapWidth + mapX] == '#') {
      hit = 1;

      if (side == 0) {
        hitDistance = (mapX - startX + (1 - stepX) / 2) / rayDirX;
      } else {
        hitDistance = (mapY - startY + (1 - stepY) / 2) / rayDirY;
      }

      if (hitDistance <= 0 || !std::isfinite(hitDistance)) {
        hitDistance = viewDepth;
      }

      // Boundary detection
      vector<pair<float, float>> p;
      for (int tx = 0; tx < 2; tx++) {
        for (int ty = 0; ty < 2; ty++) {
          float vy = (float)mapY + ty - startY;
          float vx = (float)mapX + tx - startX;
          float d = sqrt(vx * vx + vy * vy);
          if (d > epsilon) {
            float dot = (rayDirX * vx / d) + (rayDirY * vy / d);
            dot = std::max(-1.0f, std::min(1.0f, dot));
            p.push_back(make_pair(d, dot));
          }
        }
      }

      if (p.size() >= 3) {
        sort(p.begin(), p.end(),
             [](const pair<float, float> &left,
                const pair<float, float> &right) {
               return left.first < right.first;
             });

        float fBound = 0.005;
        if (acos(p.at(0).second) < fBound)
          boundary = true;
        if (acos(p.at(1).second) < fBound)
          boundary = true;
        if (acos(p.at(2).second) < fBound)
          boundary = true;
      }
    }
  }

  // Ensure distance is valid
  float finalDistance = std::max(epsilon, std::min(viewDepth, hitDistance));

  return RaycastResult{
      .hit = (hit == 1), .boundary = boundary, .finalDistance = finalDistance};
}
