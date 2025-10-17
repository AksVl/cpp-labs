#include "env_renderer.h"


using namespace std;

EnvRenderer::EnvRenderer(int screenWidth, int screenHeight, float fov, float viewDepth) {
  this->screenWidth = screenWidth;
  this->screenHeight = screenHeight;
  this->FOV = fov;
  this->viewDepth = viewDepth;
}

vector<vector<double>> EnvRenderer::render(const std::string &map, const int mapWidth,
                             const int mapHeight, const float playerX,
                             const float playerY, const float playerAngle) {
  vector<vector<double>> shade_matrix(this->screenHeight,
                                      vector<double>(this->screenWidth, 0.0));
  for (int x = 0; x < this->screenWidth; x++) {
    float rayAngle =
        (playerAngle - FOV / 2.0f) + ((float)x / (float)this->screenWidth) * FOV;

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

      if (testX < 0 || testX >= mapWidth || testY < 0 ||
          testY >= mapHeight) {
        hitWall = true;
        distanceToWall = this->viewDepth;
      } else {
        if (map[testX * mapWidth + testY] == '#') {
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

    int ceiling =
        (float)(this->screenHeight / 2.0) - this->screenHeight / ((float)distanceToWall);
    int floor = this->screenHeight - ceiling;
    double shade;
    if (hitWall && distanceToWall < this->viewDepth) {
      shade = 1.0f - (distanceToWall / this->viewDepth);
    }
    if (boundary) {
      shade = 0.0;
    }
    for (int y = 0; y < this->screenHeight; y++) {
      if (y <= ceiling) {
        shade_matrix[y][x] = 0.0;
      } else if (y > ceiling && y <= floor) {
        shade_matrix[y][x] = shade;
      } else {
        shade_matrix[y][x] = 0.0;
      }
    }
  }
  return shade_matrix;
}