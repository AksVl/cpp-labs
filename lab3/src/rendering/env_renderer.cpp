#include "env_renderer.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

EnvRenderer::EnvRenderer(int screenWidth, int screenHeight, float fov,
                         float viewDepth, Color wallColor, Color boundaryColor,
                         Color enemyColor) {
  this->screenWidth = screenWidth;
  this->screenHeight = screenHeight;
  this->FOV = fov;
  this->viewDepth = viewDepth;
  this->wallColor = wallColor;
  this->boundaryColor = boundaryColor;
  this->enemyColor = enemyColor;
}

// Original fixed-step raycasting method (prone to precision issues at large
// distances)
Frame EnvRenderer::renderEnv(const std::string &map, const int mapWidth,
                             const int mapHeight, const float playerX,
                             const float playerY, const float playerAngle) {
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
    float rayAngle = (playerAngle - FOV / 2.0f) +
                     ((float)x / (float)this->screenWidth) * FOV;

    float stepSize = 0.1f;
    float distanceToWall = 0.0f;
    bool hitWall = false;
    bool boundary = false;

    float eyeX = sinf(rayAngle);
    float eyeY = cosf(rayAngle);

    while (!hitWall && distanceToWall < this->viewDepth) {
      distanceToWall += stepSize;
      int testX = (int)(playerX + eyeX * distanceToWall);
      int testY = (int)(playerY + eyeY * distanceToWall);

      if (testX < 0 || testX >= mapWidth || testY < 0 || testY >= mapHeight) {
        hitWall = true;
        distanceToWall = this->viewDepth;
      } else {
        if (map[testY * mapWidth + testX] == '#') {
          hitWall = true;

          vector<pair<float, float>> p;
          for (int tx = 0; tx < 2; tx++)
            for (int ty = 0; ty < 2; ty++) {
              float vy = (float)testY + ty - playerY;
              float vx = (float)testX + tx - playerX;
              float d = sqrt(vx * vx + vy * vy);
              float dot = (eyeX * vx / d) + (eyeY * vy / d);
              p.push_back(make_pair(d, dot));
            }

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

    int ceiling = (float)(this->screenHeight / 2.0) -
                  this->screenHeight / ((float)distanceToWall);
    int floor = this->screenHeight - ceiling;
    double value = 0.0;

    if (hitWall && distanceToWall < this->viewDepth) {
      value = 1.0f - (distanceToWall / this->viewDepth);
    }
    if (boundary) {
      value -= 0.3;
    }

    for (int y = 0; y < this->screenHeight; y++) {
      if (y <= ceiling) {
        frame.valueMatrix[y][x] = 0.0;
      } else if (y > ceiling && y <= floor) {
        if (boundary) {
          frame.valueMatrix[y][x] = value;
          frame.redMatrix[y][x] = this->boundaryColor.R;
          frame.greenMatrix[y][x] = this->boundaryColor.G;
          frame.blueMatrix[y][x] = this->boundaryColor.B;
        } else {
          frame.valueMatrix[y][x] = value;
          frame.redMatrix[y][x] = this->wallColor.R;
          frame.greenMatrix[y][x] = this->wallColor.G;
          frame.blueMatrix[y][x] = this->wallColor.B;
        }
      } else {
        frame.valueMatrix[y][x] = 0.0;
      }
    }
  }
  return frame;
}

// New DDA (Digital Differential Analysis) raycasting method
// More precise and efficient, especially at large distances
Frame EnvRenderer::renderEnvDDA(const std::string &map, const int mapWidth,
                                const int mapHeight, const float playerX,
                                const float playerY, const float playerAngle) {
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

  // Small epsilon to prevent division by zero
  const float epsilon = 0.0001f;

  for (int x = 0; x < this->screenWidth; x++) {
    // Calculate ray position and direction
    float rayAngle = (playerAngle - FOV / 2.0f) +
                     ((float)x / (float)this->screenWidth) * FOV;
    float rayDirX = sinf(rayAngle);
    float rayDirY = cosf(rayAngle);

    // Player's current map position
    int mapX = (int)playerX;
    int mapY = (int)playerY;

    // Length of ray from current position to next x or y-side
    float sideDistX;
    float sideDistY;

    // Length of ray from one x or y-side to next x or y-side
    float deltaDistX = (fabs(rayDirX) < epsilon) ? 1e30 : fabs(1 / rayDirX);
    float deltaDistY = (fabs(rayDirY) < epsilon) ? 1e30 : fabs(1 / rayDirY);

    float perpWallDist = this->viewDepth; // Default to max distance
    int stepX;
    int stepY;

    int hit = 0; // Was there a wall hit?
    int side;    // Was a NS or a EW wall hit? (0 = x-side, 1 = y-side)
    bool boundary = false;

    // Calculate step and initial sideDist
    if (rayDirX < 0) {
      stepX = -1;
      sideDistX = (playerX - mapX) * deltaDistX;
    } else {
      stepX = 1;
      sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
    }
    if (rayDirY < 0) {
      stepY = -1;
      sideDistY = (playerY - mapY) * deltaDistY;
    } else {
      stepY = 1;
      sideDistY = (mapY + 1.0f - playerY) * deltaDistY;
    }

    // Perform DDA with safety limits
    int maxSteps = (mapWidth + mapHeight) * 2; // Prevent infinite loops
    int steps = 0;

    while (hit == 0 && steps < maxSteps) {
      steps++;

      // Jump to next map square, either in x-direction, or in y-direction
      if (sideDistX < sideDistY) {
        sideDistX += deltaDistX;
        mapX += stepX;
        side = 0;
      } else {
        sideDistY += deltaDistY;
        mapY += stepY;
        side = 1;
      }

      // Check if ray has hit a wall or is out of bounds
      if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
        hit = 1;
        perpWallDist = this->viewDepth;
      } else if (map[mapY * mapWidth + mapX] == '#') {
        hit = 1;

        // Calculate distance projected on camera direction
        if (side == 0) {
          perpWallDist = (mapX - playerX + (1 - stepX) / 2) / rayDirX;
        } else {
          perpWallDist = (mapY - playerY + (1 - stepY) / 2) / rayDirY;
        }

        // Ensure distance is positive and finite
        if (perpWallDist <= 0 || !std::isfinite(perpWallDist)) {
          perpWallDist = this->viewDepth;
        }

        // Boundary detection (for drawing wall edges)
        vector<pair<float, float>> p;
        for (int tx = 0; tx < 2; tx++) {
          for (int ty = 0; ty < 2; ty++) {
            float vy = (float)mapY + ty - playerY;
            float vx = (float)mapX + tx - playerX;
            float d = sqrt(vx * vx + vy * vy);
            // Prevent division by zero in dot product calculation
            if (d > epsilon) {
              float dot = (rayDirX * vx / d) + (rayDirY * vy / d);
              // Ensure dot product is in valid range for acos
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

    // If we hit the step limit, ensure we have a valid distance
    if (steps >= maxSteps) {
      perpWallDist = this->viewDepth;
    }

    float distanceToWall =
        std::max(epsilon, std::min(this->viewDepth, perpWallDist));

    // Calculate height of line to draw on screen
    int lineHeight = (int)(2 * this->screenHeight / distanceToWall);

    // Calculate lowest and highest pixel to fill in current stripe
    int drawStart = -lineHeight / 2 + this->screenHeight / 2;
    drawStart = std::max(0, drawStart);
    int drawEnd = lineHeight / 2 + this->screenHeight / 2;
    drawEnd = std::min(this->screenHeight - 1, drawEnd);

    // Calculate shading value based on distance
    double value = 0.0;
    if (hit && distanceToWall < this->viewDepth) {
      value = 1.0f - (distanceToWall / this->viewDepth);
      value = std::max(0.0, std::min(1.0, value)); // Clamp to [0,1]
      if (boundary) {
        value = std::max(0.0, value - 0.3);
      }
    }

    // Draw the walls, ceiling, and floor
    for (int y = 0; y < this->screenHeight; y++) {
      if (y >= drawStart && y <= drawEnd) {
        // Wall slice
        frame.valueMatrix[y][x] = value;
        if (boundary) {
          frame.redMatrix[y][x] = this->boundaryColor.R;
          frame.greenMatrix[y][x] = this->boundaryColor.G;
          frame.blueMatrix[y][x] = this->boundaryColor.B;
        } else {
          frame.redMatrix[y][x] = this->wallColor.R;
          frame.greenMatrix[y][x] = this->wallColor.G;
          frame.blueMatrix[y][x] = this->wallColor.B;
        }
      } else {
        // Ceiling and floor
        frame.valueMatrix[y][x] = 0.0;
      }
    }
  }
  return frame;
}

void EnvRenderer::renderEnemies(const std::string &map, const int mapWidth,
                                const int mapHeight, Frame &frame,
                                const std::vector<Enemy> &enemies,
                                float playerX, float playerY,
                                float playerAngle) {
  const float epsilon = 0.0001f;

  for (const Enemy &enemy : enemies) {
    // Calculate vector from player to enemy
    float dx = enemy.getX() - playerX;
    float dy = enemy.getY() - playerY;

    // Calculate distance to enemy
    float distanceToEnemy = sqrt(dx * dx + dy * dy);

    // Calculate angle to enemy relative to player's view direction
    float enemyAngle = atan2(dy, dx);
    float angleDiff = enemyAngle - playerAngle;

    // Normalize angle difference to be between -PI and PI
    while (angleDiff < -M_PI)
      angleDiff += 2 * M_PI;
    while (angleDiff > M_PI)
      angleDiff -= 2 * M_PI;

    // Check if enemy is within field of view
    if (fabs(angleDiff) < FOV / 2.0f && distanceToEnemy < this->viewDepth) {
      // Check if enemy is visible (not behind a wall)
      bool visible = true;

      // Cast a ray to the enemy to check for walls in between
      float rayDirX = sinf(enemyAngle);
      float rayDirY = cosf(enemyAngle);

      int mapX = (int)playerX;
      int mapY = (int)playerY;

      float sideDistX, sideDistY;
      float deltaDistX = (fabs(rayDirX) < epsilon) ? 1e30 : fabs(1 / rayDirX);
      float deltaDistY = (fabs(rayDirY) < epsilon) ? 1e30 : fabs(1 / rayDirY);

      int stepX, stepY;

      if (rayDirX < 0) {
        stepX = -1;
        sideDistX = (playerX - mapX) * deltaDistX;
      } else {
        stepX = 1;
        sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
      }
      if (rayDirY < 0) {
        stepY = -1;
        sideDistY = (playerY - mapY) * deltaDistY;
      } else {
        stepY = 1;
        sideDistY = (mapY + 1.0f - playerY) * deltaDistY;
      }

      // Perform DDA only until we reach enemy distance
      bool hitWall = false;
      float perpWallDist = 0.0f;
      int steps = 0;
      int maxSteps = (mapWidth + mapHeight) * 2;

      while (!hitWall && steps < maxSteps && perpWallDist < distanceToEnemy) {
        steps++;

        if (sideDistX < sideDistY) {
          sideDistX += deltaDistX;
          mapX += stepX;
          perpWallDist = (mapX - playerX + (1 - stepX) / 2) / rayDirX;
        } else {
          sideDistY += deltaDistY;
          mapY += stepY;
          perpWallDist = (mapY - playerY + (1 - stepY) / 2) / rayDirY;
        }

        // Check bounds
        if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
          break;
        }

        // Check if we hit a wall before reaching the enemy
        if (map[mapY * mapWidth + mapX] == '#' &&
            perpWallDist < distanceToEnemy) {
          hitWall = true;
          visible = false;
        }
      }

      // If enemy is visible, draw it
      if (visible) {
        // Calculate screen position based on angle difference
        int screenX = (int)((angleDiff + FOV / 2.0f) / FOV * this->screenWidth);

        // Calculate enemy size based on distance (closer = bigger)
        float sizeScale = 1.0f / distanceToEnemy;
        int enemyHeight =
            (int)(this->screenHeight * sizeScale * enemy.getHeight() / 10.0f);
        int enemyWidth =
            (int)(this->screenWidth * sizeScale * enemy.getRadius() / 10.0f);

        // Ensure minimum size
        enemyHeight = std::max(2, enemyHeight);
        enemyWidth = std::max(2, enemyWidth);

        // Calculate drawing bounds
        int startX = std::max(0, screenX - enemyWidth / 2);
        int endX = std::min(this->screenWidth - 1, screenX + enemyWidth / 2);
        int startY = std::max(0, (this->screenHeight - enemyHeight) / 2);
        int endY = std::min(this->screenHeight - 1,
                            (this->screenHeight + enemyHeight) / 2);

        // Calculate brightness based on distance
        double brightness = 1.0f - (distanceToEnemy / this->viewDepth);
        brightness =
            std::max(0.2, std::min(1.0, brightness)); // Clamp to [0.2, 1.0]

        // Draw enemy rectangle
        for (int y = startY; y <= endY; y++) {
          for (int x = startX; x <= endX; x++) {
            // Only draw if this pixel is closer than any existing wall
            if (frame.valueMatrix[y][x] < brightness) {
              frame.valueMatrix[y][x] = brightness;
              frame.redMatrix[y][x] = this->enemyColor.R;
              frame.greenMatrix[y][x] = this->enemyColor.G;
              frame.blueMatrix[y][x] = this->enemyColor.B;
            }
          }
        }
      }
    }
  }
}

Frame EnvRenderer::render(const std::string &map, const int mapWidth,
                          const int mapHeight, const float playerX,
                          const float playerY, const float playerAngle,
                          vector<Enemy> enemies) {
  Frame frame = this->renderEnvDDA(map, mapWidth, mapHeight, playerX, playerY,
                                   playerAngle);
  this->renderEnemies(map, mapWidth, mapHeight, frame, enemies, playerX,
                      playerY, playerAngle);
  return frame;
}

Frame EnvRenderer::renderAll(const std::string &map, const int mapWidth,
                             const int mapHeight, const float playerX,
                             const float playerY, const float playerAngle,
                             const std::vector<Enemy> &enemies) {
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

  const float epsilon = 0.0001f;
  const float enemyDetectionRadius = ENEMY_RADIUS;

  for (int x = 0; x < this->screenWidth; x++) {
    float rayAngle = (playerAngle - FOV / 2.0f) +
                     ((float)x / (float)this->screenWidth) * FOV;
    float rayDirX = sinf(rayAngle);
    float rayDirY = cosf(rayAngle);

    int mapX = (int)playerX;
    int mapY = (int)playerY;

    float sideDistX;
    float sideDistY;

    float deltaDistX = (fabs(rayDirX) < epsilon) ? 1e30 : fabs(1 / rayDirX);
    float deltaDistY = (fabs(rayDirY) < epsilon) ? 1e30 : fabs(1 / rayDirY);

    float perpWallDist = this->viewDepth;
    int stepX;
    int stepY;

    int hit = 0;
    int side;
    bool boundary = false;
    bool hitEnemy = false;
    float hitDistance = this->viewDepth;

    if (rayDirX < 0) {
      stepX = -1;
      sideDistX = (playerX - mapX) * deltaDistX;
    } else {
      stepX = 1;
      sideDistX = (mapX + 1.0f - playerX) * deltaDistX;
    }
    if (rayDirY < 0) {
      stepY = -1;
      sideDistY = (playerY - mapY) * deltaDistY;
    } else {
      stepY = 1;
      sideDistY = (mapY + 1.0f - playerY) * deltaDistY;
    }

    int maxSteps = (mapWidth + mapHeight) * 2;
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

      // Calculate current ray position for enemy detection
      float currentRayDist =
          (side == 0) ? (sideDistX - deltaDistX) : (sideDistY - deltaDistY);
      float currentRayX = playerX + rayDirX * currentRayDist;
      float currentRayY = playerY + rayDirY * currentRayDist;

      // Check for enemy hits
      for (const Enemy &enemy : enemies) {
        float dx = enemy.getX() - currentRayX;
        float dy = enemy.getY() - currentRayY;
        float distanceToEnemy = sqrt(dx * dx + dy * dy);

        if (distanceToEnemy < enemyDetectionRadius &&
            currentRayDist < hitDistance) {
          hitEnemy = true;
          hitDistance = currentRayDist;
          hit = 1;
          break;
        }
      }

      if (hitEnemy) {
        break;
      }

      // Check for wall hits
      if (mapX < 0 || mapX >= mapWidth || mapY < 0 || mapY >= mapHeight) {
        hit = 1;
        hitDistance = this->viewDepth;
      } else if (map[mapY * mapWidth + mapX] == '#') {
        hit = 1;

        if (side == 0) {
          hitDistance = (mapX - playerX + (1 - stepX) / 2) / rayDirX;
        } else {
          hitDistance = (mapY - playerY + (1 - stepY) / 2) / rayDirY;
        }

        if (hitDistance <= 0 || !std::isfinite(hitDistance)) {
          hitDistance = this->viewDepth;
        }

        // Boundary detection
        vector<pair<float, float>> p;
        for (int tx = 0; tx < 2; tx++) {
          for (int ty = 0; ty < 2; ty++) {
            float vy = (float)mapY + ty - playerY;
            float vx = (float)mapX + tx - playerX;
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

          //float fBound = 0.005;
          float fBound = 0.0;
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
    float finalDistance =
        std::max(epsilon, std::min(this->viewDepth, hitDistance));

    // Calculate line height - SAME FOR BOTH WALLS AND ENEMIES
    int lineHeight = (int)(this->screenHeight / finalDistance);
    ;
    if (!hitEnemy) {
      lineHeight *= 2;
    }
    // Calculate draw start and end - SAME FOR BOTH WALLS AND ENEMIES
    int drawStart = -lineHeight / 2 + this->screenHeight / 2;
    drawStart = std::max(0, drawStart);
    int drawEnd = lineHeight / 2 + this->screenHeight / 2;
    drawEnd = std::min(this->screenHeight - 1, drawEnd);

    if(hitEnemy) {
    drawStart = -lineHeight/2 + this->screenHeight / 2;
    drawStart = std::max(0, drawStart);
    drawEnd = lineHeight + this->screenHeight / 2;
    drawEnd = std::min(this->screenHeight - 1, drawEnd);
    }

    // Calculate value based on distance - SAME FOR BOTH WALLS AND ENEMIES
    double value = 0.0;
    if (hit && finalDistance < this->viewDepth) {
      value = 1.0f - (finalDistance / this->viewDepth);
      value = std::max(0.0, std::min(1.0, value));
      if (boundary && !hitEnemy) {
        value = std::max(0.0, value - 0.3);
      }
    }

    // Draw the vertical strip
    for (int y = 0; y < this->screenHeight; y++) {
      if (y >= drawStart && y <= drawEnd) {
        frame.valueMatrix[y][x] = value;
        if (hitEnemy) {
          frame.redMatrix[y][x] = this->enemyColor.R;
          frame.greenMatrix[y][x] = this->enemyColor.G;
          frame.blueMatrix[y][x] = this->enemyColor.B;
        } else if (boundary) {
          frame.redMatrix[y][x] = this->boundaryColor.R;
          frame.greenMatrix[y][x] = this->boundaryColor.G;
          frame.blueMatrix[y][x] = this->boundaryColor.B;
        } else {
          frame.redMatrix[y][x] = this->wallColor.R;
          frame.greenMatrix[y][x] = this->wallColor.G;
          frame.blueMatrix[y][x] = this->wallColor.B;
        }
      } else {
        // Ceiling or floor
        frame.valueMatrix[y][x] = 0.0;
      }
    }
  }
  return frame;
}