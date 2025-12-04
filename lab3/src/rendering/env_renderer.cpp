#include "env_renderer.h"
#include "../objects/game_object.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

EnvRenderer::EnvRenderer(int screenWidth, int screenHeight, float fov,
                         float viewDepth) {
  this->screenWidth = screenWidth;
  this->screenHeight = screenHeight;
  this->FOV = fov;
  this->viewDepth = viewDepth;
}

// // Original fixed-step raycasting method (prone to precision issues at large
// // distances)
// Frame EnvRenderer::renderEnv(const std::string &map, const int mapWidth,
//                              const int mapHeight, const float playerX,
//                              const float playerY, const float playerAngle) {
//   vector<vector<double>> valueMatrix(this->screenHeight,
//                                      vector<double>(this->screenWidth, 0.0));
//   vector<vector<short>> redMatrix(this->screenHeight,
//                                   vector<short>(this->screenWidth, 0));
//   vector<vector<short>> greenMatrix(this->screenHeight,
//                                     vector<short>(this->screenWidth, 0));
//   vector<vector<short>> blueMatrix(this->screenHeight,
//                                    vector<short>(this->screenWidth, 0));

//   Frame frame = {.valueMatrix = valueMatrix,
//                  .redMatrix = redMatrix,
//                  .greenMatrix = greenMatrix,
//                  .blueMatrix = blueMatrix};

//   for (int x = 0; x < this->screenWidth; x++) {
//     float rayAngle = (playerAngle - FOV / 2.0f) +
//                      ((float)x / (float)this->screenWidth) * FOV;

//     float stepSize = 0.1f;
//     float distanceToWall = 0.0f;
//     bool hitWall = false;
//     bool boundary = false;

//     float eyeX = sinf(rayAngle);
//     float eyeY = cosf(rayAngle);

//     while (!hitWall && distanceToWall < this->viewDepth) {
//       distanceToWall += stepSize;
//       int testX = (int)(playerX + eyeX * distanceToWall);
//       int testY = (int)(playerY + eyeY * distanceToWall);

//       if (testX < 0 || testX >= mapWidth || testY < 0 || testY >= mapHeight)
//       {
//         hitWall = true;
//         distanceToWall = this->viewDepth;
//       } else {
//         if (map[testY * mapWidth + testX] == '#') {
//           hitWall = true;

//           vector<pair<float, float>> p;
//           for (int tx = 0; tx < 2; tx++)
//             for (int ty = 0; ty < 2; ty++) {
//               float vy = (float)testY + ty - playerY;
//               float vx = (float)testX + tx - playerX;
//               float d = sqrt(vx * vx + vy * vy);
//               float dot = (eyeX * vx / d) + (eyeY * vy / d);
//               p.push_back(make_pair(d, dot));
//             }

//           sort(p.begin(), p.end(),
//                [](const pair<float, float> &left,
//                   const pair<float, float> &right) {
//                  return left.first < right.first;
//                });

//           float fBound = 0.005;
//           if (acos(p.at(0).second) < fBound)
//             boundary = true;
//           if (acos(p.at(1).second) < fBound)
//             boundary = true;
//           if (acos(p.at(2).second) < fBound)
//             boundary = true;
//         }
//       }
//     }

//     int ceiling = (float)(this->screenHeight / 2.0) -
//                   this->screenHeight / ((float)distanceToWall);
//     int floor = this->screenHeight - ceiling;
//     double value = 0.0;

//     if (hitWall && distanceToWall < this->viewDepth) {
//       value = 1.0f - (distanceToWall / this->viewDepth);
//     }
//     if (boundary) {
//       value -= 0.3;
//     }

//     for (int y = 0; y < this->screenHeight; y++) {
//       if (y <= ceiling) {
//         frame.valueMatrix[y][x] = 0.0;
//       } else if (y > ceiling && y <= floor) {
//         if (boundary) {
//           frame.valueMatrix[y][x] = value;
//           frame.redMatrix[y][x] = this->getBoundaryColor().R;
//           frame.greenMatrix[y][x] = this->getBoundaryColor().G;
//           frame.blueMatrix[y][x] = this->getBoundaryColor().B;
//         } else {
//           frame.valueMatrix[y][x] = value;
//           frame.redMatrix[y][x] = this->getWallColor().R;
//           frame.greenMatrix[y][x] = this->getWallColor().G;
//           frame.blueMatrix[y][x] = this->getWallColor().B;
//         }
//       } else {
//         frame.valueMatrix[y][x] = 0.0;
//       }
//     }
//   }
//   return frame;
// }
// // New DDA (Digital Differential Analysis) raycasting method
// // More precise and efficient, especially at large distances
// Frame EnvRenderer::renderEnvDDA(const std::string &map, const int mapWidth,
//                                 const int mapHeight, const float playerX,
//                                 const float playerY, const float playerAngle)
//                                 {
//   vector<vector<double>> valueMatrix(this->screenHeight,
//                                      vector<double>(this->screenWidth, 0.0));
//   vector<vector<short>> redMatrix(this->screenHeight,
//                                   vector<short>(this->screenWidth, 0));
//   vector<vector<short>> greenMatrix(this->screenHeight,
//                                     vector<short>(this->screenWidth, 0));
//   vector<vector<short>> blueMatrix(this->screenHeight,
//                                    vector<short>(this->screenWidth, 0));

//   Frame frame = {.valueMatrix = valueMatrix,
//                  .redMatrix = redMatrix,
//                  .greenMatrix = greenMatrix,
//                  .blueMatrix = blueMatrix};

//   // Small epsilon to prevent division by zero
//   const float epsilon = 0.0001f;

//   for (int x = 0; x < this->screenWidth; x++) {
//     // Calculate ray position and direction
//     float rayAngle = (playerAngle - FOV / 2.0f) +
//                      ((float)x / (float)this->screenWidth) * FOV;
//     float rayDirX = sinf(rayAngle);
//     float rayDirY = cosf(rayAngle);

//     // Player's current map position
//     int mapX = (int)playerX;
//     int mapY = (int)playerY;

//     // Length of ray from current position to next x or y-side
//     float sideDistX;
//     float sideDistY;

//     // Length of ray from one x or y-side to next x or y-side
//     float deltaDistX = (fabs(rayDirX) < epsilon) ? 1e30 : fabs(1 / rayDirX);
//     float deltaDistY = (fabs(rayDirY) < epsilon) ? 1e30 : fabs(1 / rayDirY);

//     float perpWallDist = this->viewDepth; // Default to max distance
//     int stepX;
//     int stepY;

//     int hit = 0; // Was there a wall hit?
//     int side;    // Was a NS or a EW wall hit? (0 = x-side, 1 = y-side)
//     bool boundary = false;

//     // Calculate step and initial sideDist
//     if (rayDirX < 0) {
//       stepX = -1;
//       sideDistX = (playerX - mapX) * deltaDistX;
//     } else {
//       stepX = 1;
//       sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
//     }
//     if (rayDirY < 0) {
//       stepY = -1;
//       sideDistY = (playerY - mapY) * deltaDistY;
//     } else {
//       stepY = 1;
//       sideDistY = (mapY + 1.0f - playerY) * deltaDistY;
//     }

//     // Perform DDA with safety limits
//     int maxSteps = (mapWidth + mapHeight) * 2; // Prevent infinite loops
//     int steps = 0;

//     while (hit == 0 && steps < maxSteps) {
//       steps++;

//       // Jump to next map square, either in x-direction, or in y-direction
//       if (sideDistX < sideDistY) {
//         sideDistX += deltaDistX;
//         mapX += stepX;
//         side = 0;
//       } else {
//         sideDistY += deltaDistY;
//         mapY += stepY;
//         side = 1;
//       }

//       // Check if ray has hit a wall or is out of bounds
//       if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
//         hit = 1;
//         perpWallDist = this->viewDepth;
//       } else if (map[mapY * mapWidth + mapX] == '#') {
//         hit = 1;

//         // Calculate distance projected on camera direction
//         if (side == 0) {
//           perpWallDist = (mapX - playerX + (1 - stepX) / 2) / rayDirX;
//         } else {
//           perpWallDist = (mapY - playerY + (1 - stepY) / 2) / rayDirY;
//         }

//         // Ensure distance is positive and finite
//         if (perpWallDist <= 0 || !std::isfinite(perpWallDist)) {
//           perpWallDist = this->viewDepth;
//         }

//         // Boundary detection (for drawing wall edges)
//         vector<pair<float, float>> p;
//         for (int tx = 0; tx < 2; tx++) {
//           for (int ty = 0; ty < 2; ty++) {
//             float vy = (float)mapY + ty - playerY;
//             float vx = (float)mapX + tx - playerX;
//             float d = sqrt(vx * vx + vy * vy);
//             // Prevent division by zero in dot product calculation
//             if (d > epsilon) {
//               float dot = (rayDirX * vx / d) + (rayDirY * vy / d);
//               // Ensure dot product is in valid range for acos
//               dot = std::max(-1.0f, std::min(1.0f, dot));
//               p.push_back(make_pair(d, dot));
//             }
//           }
//         }

//         if (p.size() >= 3) {
//           sort(p.begin(), p.end(),
//                [](const pair<float, float> &left,
//                   const pair<float, float> &right) {
//                  return left.first < right.first;
//                });

//           float fBound = 0.005;
//           if (acos(p.at(0).second) < fBound)
//             boundary = true;
//           if (acos(p.at(1).second) < fBound)
//             boundary = true;
//           if (acos(p.at(2).second) < fBound)
//             boundary = true;
//         }
//       }
//     }

//     // If we hit the step limit, ensure we have a valid distance
//     if (steps >= maxSteps) {
//       perpWallDist = this->viewDepth;
//     }

//     float distanceToWall =
//         std::max(epsilon, std::min(this->viewDepth, perpWallDist));

//     // Calculate height of line to draw on screen
//     int lineHeight = (int)(2 * this->screenHeight / distanceToWall);

//     // Calculate lowest and highest pixel to fill in current stripe
//     int drawStart = -lineHeight / 2 + this->screenHeight / 2;
//     drawStart = std::max(0, drawStart);
//     int drawEnd = lineHeight / 2 + this->screenHeight / 2;
//     drawEnd = std::min(this->screenHeight - 1, drawEnd);

//     // Calculate shading value based on distance
//     double value = 0.0;
//     if (hit && distanceToWall < this->viewDepth) {
//       value = 1.0f - (distanceToWall / this->viewDepth);
//       value = std::max(0.0, std::min(1.0, value)); // Clamp to [0,1]
//       if (boundary) {
//         value = std::max(0.0, value - 0.3);
//       }
//     }

//     // Draw the walls, ceiling, and floor
//     for (int y = 0; y < this->screenHeight; y++) {
//       if (y >= drawStart && y <= drawEnd) {
//         // Wall slice
//         frame.valueMatrix[y][x] = value;
//         if (boundary) {
//           frame.redMatrix[y][x] = this->getBoundaryColor().R;
//           frame.greenMatrix[y][x] = this->getBoundaryColor().G;
//           frame.blueMatrix[y][x] = this->getBoundaryColor().B;
//         } else {
//           frame.redMatrix[y][x] = this->getWallColor().R;
//           frame.greenMatrix[y][x] = this->getWallColor().G;
//           frame.blueMatrix[y][x] = this->getWallColor().B;
//         }
//       } else {
//         // Ceiling and floor
//         frame.valueMatrix[y][x] = 0.0;
//       }
//     }
//   }
//   return frame;
// }

// Frame EnvRenderer::renderAll(const std::string &map, const int mapWidth,
//                              const int mapHeight, const float playerX,
//                              const float playerY, const float playerAngle,
//                              std::vector<Enemy> &enemies, EndPoint endPoint)
//                              {
//   vector<vector<double>> valueMatrix(this->screenHeight,
//                                      vector<double>(this->screenWidth, 0.0));
//   vector<vector<short>> redMatrix(this->screenHeight,
//                                   vector<short>(this->screenWidth, 0));
//   vector<vector<short>> greenMatrix(this->screenHeight,
//                                     vector<short>(this->screenWidth, 0));
//   vector<vector<short>> blueMatrix(this->screenHeight,
//                                    vector<short>(this->screenWidth, 0));

//   Frame frame = {.valueMatrix = valueMatrix,
//                  .redMatrix = redMatrix,
//                  .greenMatrix = greenMatrix,
//                  .blueMatrix = blueMatrix};

//   const float epsilon = 0.0001f;
//   float enemyDetectionRadius = ENEMY_RADIUS;

//   for (int x = 0; x < this->screenWidth; x++) {
//     float rayAngle = (playerAngle - FOV / 2.0f) +
//                      ((float)x / (float)this->screenWidth) * FOV;
//     float rayDirX = sinf(rayAngle);
//     float rayDirY = cosf(rayAngle);

//     int mapX = (int)playerX;
//     int mapY = (int)playerY;

//     float sideDistX;
//     float sideDistY;

//     float deltaDistX = (fabs(rayDirX) < epsilon) ? 1e30 : fabs(1 / rayDirX);
//     float deltaDistY = (fabs(rayDirY) < epsilon) ? 1e30 : fabs(1 / rayDirY);

//     float perpWallDist = this->viewDepth;
//     int stepX;
//     int stepY;

//     int hit = 0;
//     int side;
//     bool boundary = false;
//     bool hitEnemy = false;
//     bool hitEndPoint = false;
//     float hitDistance = this->viewDepth;

//     if (rayDirX < 0) {
//       stepX = -1;
//       sideDistX = (playerX - mapX) * deltaDistX;
//     } else {
//       stepX = 1;
//       sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
//     }
//     if (rayDirY < 0) {
//       stepY = -1;
//       sideDistY = (playerY - mapY) * deltaDistY;
//     } else {
//       stepY = 1;
//       sideDistY = (mapY + 1.0f - playerY) * deltaDistY;
//     }

//     int maxSteps = (mapWidth + mapHeight) * 2;
//     int steps = 0;

//     while (hit == 0 && steps < maxSteps) {
//       steps++;

//       if (sideDistX < sideDistY) {
//         sideDistX += deltaDistX;
//         mapX += stepX;
//         side = 0;
//       } else {
//         sideDistY += deltaDistY;
//         mapY += stepY;
//         side = 1;
//       }

//       // Calculate current ray position for enemy detection
//       float currentRayDist =
//           (side == 0) ? (sideDistX - deltaDistX) : (sideDistY - deltaDistY);
//       float currentRayX = playerX + rayDirX * currentRayDist;
//       float currentRayY = playerY + rayDirY * currentRayDist;

//       // Check for enemy hits
//       for (const Enemy &enemy : enemies) {
//         enemyDetectionRadius = enemy.getRadius();
//         float dx = enemy.getX() - currentRayX;
//         float dy = enemy.getY() - currentRayY;
//         float distanceToEnemy = sqrt(dx * dx + dy * dy);

//         float ddx = enemy.getX() - playerX;
//         float ddy = enemy.getY() - playerY;
//         float actualDistanceToEnemy = sqrt(ddx * ddx + ddy * ddy);

//         if (distanceToEnemy < enemyDetectionRadius &&
//             currentRayDist < hitDistance) {
//           hitEnemy = true;
//           hitDistance = actualDistanceToEnemy;
//           hit = 1;
//           break;
//         }
//       }

//       // Check for endpoint hits
//       float dx = (endPoint).getX() - currentRayX;
//       float dy = (endPoint).getY() - currentRayY;
//       float distanceToEndPoint = sqrt(dx * dx + dy * dy);

//       float ddx = (endPoint).getX() - playerX;
//       float ddy = (endPoint).getY() - playerY;
//       float actualDistanceToEndPoint = sqrt(ddx * ddx + ddy * ddy);

//       if (distanceToEndPoint < (endPoint).getRadius() &&
//           currentRayDist < hitDistance) {
//         hitEndPoint = true;
//         hitDistance = actualDistanceToEndPoint;
//         hit = 1;
//         break;
//       }

//       if (hitEnemy) {
//         break;
//       }

//       // Check for wall hits
//       if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
//         hit = 1;
//         hitDistance = this->viewDepth;
//       } else if (map[mapY * mapWidth + mapX] == '#') {
//         hit = 1;

//         if (side == 0) {
//           hitDistance = (mapX - playerX + (1 - stepX) / 2) / rayDirX;
//         } else {
//           hitDistance = (mapY - playerY + (1 - stepY) / 2) / rayDirY;
//         }

//         if (hitDistance <= 0 || !std::isfinite(hitDistance)) {
//           hitDistance = this->viewDepth;
//         }

//         // Boundary detection
//         vector<pair<float, float>> p;
//         for (int tx = 0; tx < 2; tx++) {
//           for (int ty = 0; ty < 2; ty++) {
//             float vy = (float)mapY + ty - playerY;
//             float vx = (float)mapX + tx - playerX;
//             float d = sqrt(vx * vx + vy * vy);
//             if (d > epsilon) {
//               float dot = (rayDirX * vx / d) + (rayDirY * vy / d);
//               dot = std::max(-1.0f, std::min(1.0f, dot));
//               p.push_back(make_pair(d, dot));
//             }
//           }
//         }

//         if (p.size() >= 3) {
//           sort(p.begin(), p.end(),
//                [](const pair<float, float> &left,
//                   const pair<float, float> &right) {
//                  return left.first < right.first;
//                });

//           float fBound = 0.005;
//           if (acos(p.at(0).second) < fBound)
//             boundary = true;
//           if (acos(p.at(1).second) < fBound)
//             boundary = true;
//           if (acos(p.at(2).second) < fBound)
//             boundary = true;
//         }
//       }
//     }

//     // Ensure distance is valid
//     float distanceToMap =
//         std::max(epsilon, std::min(this->viewDepth, hitDistance));

//     // Calculate line height - SAME FOR BOTH WALLS AND ENEMIES
//     int lineHeight = 2 * (int)(this->screenHeight / distanceToMap);

//     // Calculate draw start and end - SAME FOR BOTH WALLS AND ENEMIES
//     int drawStart = -lineHeight / 2 + this->screenHeight / 2;
//     drawStart = std::max(0, drawStart);
//     int drawEnd = lineHeight / 2 + this->screenHeight / 2;
//     drawEnd = std::min(this->screenHeight - 1, drawEnd);

//     // Calculate value based on distance - SAME FOR BOTH WALLS AND ENEMIES
//     double value = 0.0;
//     if (hit && distanceToMap < this->viewDepth) {
//       value = 1.0f - (distanceToMap / this->viewDepth);
//       value = std::max(0.0, std::min(1.0, value));
//       if (boundary && !hitEnemy) {
//         value = std::max(0.0, value - 0.3);
//       }
//     }

//     // Draw the vertical strip
//     for (int y = 0; y < this->screenHeight; y++) {
//       if (y >= drawStart && y <= drawEnd) {
//         frame.valueMatrix[y][x] = value;
//         if (hitEnemy) {
//           frame.redMatrix[y][x] = this->enemyColor.R;
//           frame.greenMatrix[y][x] = this->enemyColor.G;
//           frame.blueMatrix[y][x] = this->enemyColor.B;
//         } else if (hitEndPoint) {
//           frame.redMatrix[y][x] = this->endPointColor.R;
//           frame.greenMatrix[y][x] = this->endPointColor.G;
//           frame.blueMatrix[y][x] = this->endPointColor.B;
//         } else if (boundary) {
//           frame.redMatrix[y][x] = this->getBoundaryColor().R;
//           frame.greenMatrix[y][x] = this->getBoundaryColor().G;
//           frame.blueMatrix[y][x] = this->getBoundaryColor().B;
//         } else {
//           frame.redMatrix[y][x] = this->getWallColor().R;
//           frame.greenMatrix[y][x] = this->getWallColor().G;
//           frame.blueMatrix[y][x] = this->getWallColor().B;
//         }
//       } else {
//         // Ceiling or floor
//         frame.valueMatrix[y][x] = 0.0;
//       }
//     }
//   }
//   return frame;
// }

Frame EnvRenderer::render(float viewX, float viewY, float viewAngle, Map map,
                          std::vector<GameObject *> objects) {

  vector<vector<double>> valueMatrix(this->screenHeight,
                                     vector<double>(this->screenWidth, 0.0));
  vector<vector<short>> redMatrix(this->screenHeight,
                                  vector<short>(this->screenWidth, 0));
  vector<vector<short>> greenMatrix(this->screenHeight,
                                    vector<short>(this->screenWidth, 0));
  vector<vector<short>> blueMatrix(this->screenHeight,
                                   vector<short>(this->screenWidth, 0));

  Frame frame = {.valueMatrix = valueMatrix,
                 .redMatrix = redMatrix,
                 .greenMatrix = greenMatrix,
                 .blueMatrix = blueMatrix};

  for (int x = 0; x < this->screenWidth; x++) {
    float rayAngle =
        (viewAngle - FOV / 2.0f) + ((float)x / (float)this->screenWidth) * FOV;

    VectorRaycastResult result =
        map.castVectorRay(viewX, viewY, rayAngle, this->viewDepth, objects);

    int lineHeight = 0;
    int drawStart = 0, drawEnd = 0;
    double value = 0.0;

    if (result.hitType == RayHitType::WALL ||
        result.hitType == RayHitType::BOUNDARY) {
      lineHeight = 2 * (int)(this->screenHeight / result.distanceToMap);
      drawStart = -lineHeight / 2 + this->screenHeight / 2;
      drawStart = std::max(0, drawStart);
      drawEnd = lineHeight / 2 + this->screenHeight / 2;
      drawEnd = std::min(this->screenHeight - 1, drawEnd);

      if (result.distanceToMap < this->viewDepth) {
        value = 1.0f - (result.distanceToMap / this->viewDepth);
        value = std::max(0.0, std::min(1.0, value));
        if (result.hitType == RayHitType::BOUNDARY) {
          value = std::max(0.0, value - 0.3);
        }
      }
    }

    if (result.hitType == RayHitType::WALL ||
        result.hitType == RayHitType::BOUNDARY) {
      for (int y = 0; y < this->screenHeight; y++) {
        if (y >= drawStart && y <= drawEnd) {
          frame.valueMatrix[y][x] = value;
          if (result.hitType == RayHitType::BOUNDARY) {
            frame.redMatrix[y][x] = map.getBoundaryColor().R;
            frame.greenMatrix[y][x] = map.getBoundaryColor().G;
            frame.blueMatrix[y][x] = map.getBoundaryColor().B;
          } else if (result.hitType == RayHitType::WALL) {
            frame.redMatrix[y][x] = map.getWallColor().R;
            frame.greenMatrix[y][x] = map.getWallColor().G;
            frame.blueMatrix[y][x] = map.getWallColor().B;
          }
        } else {
          // Ceiling or floor
          frame.valueMatrix[y][x] = 0.0;
        }
      }
    } else {
      for (int y = 0; y < this->screenHeight; y++) {
        frame.valueMatrix[y][x] = 0.0;
      }
    }
    if (!result.objectHits.empty()) {
      for (auto it = result.objectHits.rbegin(); it != result.objectHits.rend();
           ++it) {
        auto &objectHitPair = *it;
        GameObject *obj = objectHitPair.first;
        float objectDistance = objectHitPair.second;

        if (obj != nullptr && objectDistance < this->viewDepth) {
          // Only draw object if it's in front of the wall
          if (result.hitType == RayHitType::NONE ||
              objectDistance < result.distanceToMap) {
            int objectLineHeight =
                obj->getHeight() * (int)(this->screenHeight / objectDistance);

            int objectBaseY = this->screenHeight / 2;
            float heightOffsetScreen =
                obj->getHeightOffset() * this->screenHeight / objectDistance;

            int objectDrawStart =
                objectBaseY - objectLineHeight / 2 - heightOffsetScreen;
            objectDrawStart = std::max(0, objectDrawStart);

            int objectDrawEnd =
                objectBaseY + objectLineHeight / 2 - heightOffsetScreen;
            objectDrawEnd = std::min(this->screenHeight - 1, objectDrawEnd);

            double objectValue = 1.0f - (objectDistance / this->viewDepth);
            objectValue = std::max(0.0, std::min(1.0, objectValue));
            for (int y = objectDrawStart; y <= objectDrawEnd; y++) {
              frame.valueMatrix[y][x] = objectValue;
              frame.redMatrix[y][x] = obj->getColor().R;
              frame.greenMatrix[y][x] = obj->getColor().G;
              frame.blueMatrix[y][x] = obj->getColor().B;
            }
          }
        }
      }
    }
  }
  return frame;
}

// Frame EnvRenderer::renderWithDoubleRays(float viewX, float viewY, float
// viewAngle, Map map,
//                           std::vector<GameObject *> objects) {

//   vector<vector<double>> valueMatrix(this->screenHeight,
//                                      vector<double>(this->screenWidth, 0.0));
//   vector<vector<short>> redMatrix(this->screenHeight,
//                                   vector<short>(this->screenWidth, 0));
//   vector<vector<short>> greenMatrix(this->screenHeight,
//                                     vector<short>(this->screenWidth, 0));
//   vector<vector<short>> blueMatrix(this->screenHeight,
//                                    vector<short>(this->screenWidth, 0));

//   Frame frame = {.valueMatrix = valueMatrix,
//                  .redMatrix = redMatrix,
//                  .greenMatrix = greenMatrix,
//                  .blueMatrix = blueMatrix};

//   for (int x = 0; x < this->screenWidth; x++) {
//     float rayAngle =
//         (viewAngle - FOV / 2.0f) + ((float)x / (float)this->screenWidth) *
//         FOV;

//     // Cast ray and get results
//     DoubleRayscastResult result =
//         map.castDoubleRay(viewX, viewY, rayAngle, this->viewDepth, objects);

//     // Calculate line height
//     int lineHeight = 2 * (int)(this->screenHeight / result.distanceToMap);
//     int objectLineHeight = 0;
//     int objectDrawStart = 0;
//     int objectDrawEnd = 0;
//     if (objectHitPair.first != nullptr) {
//       objectLineHeight = objectHitPair.first->getHeight() *
//                          (int)(this->screenHeight /
//                          objectHitPair.second);

//       int objectBaseY = this->screenHeight / 2;

//       float heightOffsetScreen =
//       objectHitPair.first->getHeightOffset() *
//                                  this->screenHeight /
//                                  objectHitPair.second;

//       objectDrawStart = objectBaseY - objectLineHeight / 2 -
//       heightOffsetScreen; objectDrawStart = std::max(0, objectDrawStart);

//       objectDrawEnd = objectBaseY + objectLineHeight / 2 -
//       heightOffsetScreen; objectDrawEnd = std::min(this->screenHeight - 1,
//       objectDrawEnd);
//     }
//     // Calculate draw start and end
//     int drawStart = -lineHeight / 2 + this->screenHeight / 2;
//     drawStart = std::max(0, drawStart);
//     int drawEnd = lineHeight / 2 + this->screenHeight / 2;
//     drawEnd = std::min(this->screenHeight - 1, drawEnd);

//     // Calculate value based on distance
//     double value = 0.0;
//     double objectValue = 0.0;
//     if (result.hitType != RayHitType::NONE &&
//         result.distanceToMap < this->viewDepth) {
//       value = 1.0f - (result.distanceToMap / this->viewDepth);
//       value = std::max(0.0, std::min(1.0, value));
//       if (result.hitType == RayHitType::BOUNDARY) {
//         value = std::max(0.0, value - 0.3);
//       }
//     }
//     if (result.hitType == RayHitType::OBJECT &&
//         objectHitPair.second < this->viewDepth) {
//       objectValue = 1.0f - (objectHitPair.second / this->viewDepth);
//       objectValue = std::max(0.0, std::min(1.0, objectValue));
//     }

//     // Draw the vertical strip
//     for (int y = 0; y < this->screenHeight; y++) {
//       if (y >= drawStart && y <= drawEnd) {
//         frame.valueMatrix[y][x] = value;
//         if (result.hitType == RayHitType::BOUNDARY) {
//           frame.redMatrix[y][x] = map.getBoundaryColor().R;
//           frame.greenMatrix[y][x] = map.getBoundaryColor().G;
//           frame.blueMatrix[y][x] = map.getBoundaryColor().B;
//         } else if (result.hitType == RayHitType::WALL ||
//                    result.hitType == RayHitType::OBJECT) {
//           frame.redMatrix[y][x] = map.getWallColor().R;
//           frame.greenMatrix[y][x] = map.getWallColor().G;
//           frame.blueMatrix[y][x] = map.getWallColor().B;
//         }
//       } else {
//         // Ceiling or floor
//         frame.valueMatrix[y][x] = 0.0;
//       }
//       if (result.hitType == RayHitType::OBJECT) {
//         if (y >= objectDrawStart && y <= objectDrawEnd) {
//           frame.valueMatrix[y][x] = objectValue;
//           frame.redMatrix[y][x] = objectHitPair.first->getColor().R;
//           frame.greenMatrix[y][x] = objectHitPair.first->getColor().G;
//           frame.blueMatrix[y][x] = objectHitPair.first->getColor().B;
//         }
//       }
//     }
//   }
//   return frame;
// }