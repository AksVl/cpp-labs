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