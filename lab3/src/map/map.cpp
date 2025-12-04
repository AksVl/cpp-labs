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

RaycastResult Map::castRayMapOnly(const float startX, const float startY,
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
  bool boundary = false;
  int side;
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
  RayHitType hitResult;
  if (hit) {
    if (boundary) {
      hitResult = RayHitType::BOUNDARY;
    } else {
      hitResult = RayHitType::WALL;
    }
  } else {
    hitResult = RayHitType::NONE;
    finalDistance = viewDepth;
  }
  return RaycastResult{.hitType = hitResult, .finalDistance = finalDistance};
}

RaycastResult Map::castRay(const float startX, const float startY,
                           const float rayAngle, const float viewDepth,
                           const std::vector<GameObject *> objects) {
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
  bool boundary = false;
  bool objectHit = false;
  int side;
  float hitDistance = viewDepth;
  GameObject *closestObject = nullptr; // Store closest hit object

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

  // Store closest object hit distance
  float closestObjectDistance = viewDepth;

  while (hit == 0 && steps < maxSteps) {
    steps++;

    // Track the distance to the next grid line before stepping
    float nextGridDistance = 0.0f;
    bool willStepX = false;

    if (sideDistX < sideDistY) {
      nextGridDistance = sideDistX;
      willStepX = true;
    } else {
      nextGridDistance = sideDistY;
      willStepX = false;
    }

    // Check for object hits before stepping to next grid
    if (!objectHit && objects.size() > 0) {
      // Calculate current ray position along the ray
      float currentRayDistance = nextGridDistance;
      float rayX = startX + rayDirX * currentRayDistance;
      float rayY = startY + rayDirY * currentRayDistance;

      for (auto *obj : objects) {
        // Skip if object is behind us (dot product negative)
        float toObjX = obj->getX() - startX;
        float toObjY = obj->getY() - startY;
        float dotProduct = toObjX * rayDirX + toObjY * rayDirY;

        if (dotProduct <= epsilon)
          continue; // Object is behind ray

        // Calculate perpendicular distance from ray to object center
        float perpDistance = fabs(toObjX * rayDirY - toObjY * rayDirX);

        if (perpDistance < obj->getRadius()) {
          // Ray hits the object!
          // Calculate actual distance to intersection point
          float intersectDistance =
              dotProduct - sqrt(obj->getRadius() * obj->getRadius() -
                                perpDistance * perpDistance);

          // Ensure intersection is in front of ray and closer than current
          // closest
          if (intersectDistance > epsilon &&
              intersectDistance < closestObjectDistance &&
              intersectDistance <= currentRayDistance) {

            closestObjectDistance = intersectDistance;
            closestObject = obj;
            objectHit = true;
          }
        }
      }
    }

    // If we hit an object that's closer than the next grid line, break
    if (objectHit && closestObjectDistance <= nextGridDistance + epsilon) {
      hit = 1;
      hitDistance = closestObjectDistance;
      break;
    }

    // Continue with DDA stepping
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

      // If we have a closer object hit, use that instead
      if (objectHit && closestObjectDistance < hitDistance) {
        hitDistance = closestObjectDistance;
        break;
      }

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

    // Check if we've passed any object without hitting it
    // (object might be between current and next grid line)
    if (!objectHit && objects.size() > 0) {
      // Calculate ray position at middle of current step
      float stepProgress = 0.5f; // Check halfway through the step
      float checkDistance =
          nextGridDistance +
          stepProgress * (willStepX ? deltaDistX : deltaDistY);
      float checkX = startX + rayDirX * checkDistance;
      float checkY = startY + rayDirY * checkDistance;

      for (auto *obj : objects) {
        float toObjX = obj->getX() - startX;
        float toObjY = obj->getY() - startY;
        float dotProduct = toObjX * rayDirX + toObjY * rayDirY;

        if (dotProduct <= epsilon)
          continue;

        // Check if object is within this step segment
        if (dotProduct > nextGridDistance - deltaDistX &&
            dotProduct < nextGridDistance) {

          float perpDistance = fabs(toObjX * rayDirY - toObjY * rayDirX);

          if (perpDistance < obj->getRadius()) {
            float intersectDistance =
                dotProduct - sqrt(obj->getRadius() * obj->getRadius() -
                                  perpDistance * perpDistance);

            if (intersectDistance > epsilon &&
                intersectDistance < closestObjectDistance) {

              closestObjectDistance = intersectDistance;
              closestObject = obj;
              objectHit = true;

              // If object is closer than wall, break now
              if (closestObjectDistance < hitDistance) {
                hit = 1;
                hitDistance = closestObjectDistance;
                break;
              }
            }
          }
        }
      }

      if (objectHit && hit == 1) {
        break;
      }
    }
  }

  // Handle case where object is hit but loop completed without setting hit
  if (!hit && objectHit && closestObjectDistance < viewDepth) {
    hit = 1;
    hitDistance = closestObjectDistance;
  }

  // Ensure distance is valid
  float finalDistance = std::max(epsilon, std::min(viewDepth, hitDistance));
  RayHitType hitResult;

  if (hit) {
    if (objectHit && closestObject != nullptr) {
      hitResult = RayHitType::OBJECT;
      // Store reference to hit object if RaycastResult has that field
    } else if (boundary) {
      hitResult = RayHitType::BOUNDARY;
    } else {
      hitResult = RayHitType::WALL;
    }
  } else {
    hitResult = RayHitType::NONE;
    finalDistance = viewDepth;
  }

  return RaycastResult{.hitType = hitResult,
                       .finalDistance = finalDistance,
                       .hitObject = closestObject};
}

DoubleRayscastResult
Map::castDoubleRay(const float startX, const float startY, const float rayAngle,
                   const float viewDepth,
                   const std::vector<GameObject *> objects) {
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
  bool boundary = false;
  bool objectHit = false;
  int side;
  float wallDistance = viewDepth;
  float objectDistance = viewDepth;
  GameObject *hitObject = nullptr;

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

  // We need to track if we've hit an object and continue tracing to find the
  // wall
  bool continueAfterObject = false;
  float distanceToNextGrid = 0.0f;

  while ((!hit || continueAfterObject) && steps < maxSteps) {
    steps++;

    // Calculate distance to next grid line
    if (sideDistX < sideDistY) {
      distanceToNextGrid = sideDistX;
    } else {
      distanceToNextGrid = sideDistY;
    }

    // Only check for objects if we haven't hit one yet
    if (!objectHit && !continueAfterObject) {
      // Check for object hits at the current ray position
      float currentRayDistance = distanceToNextGrid;
      float rayX = startX + rayDirX * currentRayDistance;
      float rayY = startY + rayDirY * currentRayDistance;

      for (auto *obj : objects) {
        // Calculate vector to object
        float toObjX = obj->getX() - startX;
        float toObjY = obj->getY() - startY;
        float dotProduct = toObjX * rayDirX + toObjY * rayDirY;

        // Skip if object is behind us
        if (dotProduct <= epsilon)
          continue;

        // Check if object is within current step
        if (dotProduct > currentRayDistance - deltaDistX &&
            dotProduct < currentRayDistance + deltaDistX) {

          // Calculate perpendicular distance from ray to object center
          float perpDistance = fabs(toObjX * rayDirY - toObjY * rayDirX);

          if (perpDistance < obj->getRadius()) {
            // Calculate actual intersection distance
            float intersectDistance =
                dotProduct - sqrt(obj->getRadius() * obj->getRadius() -
                                  perpDistance * perpDistance);

            // Ensure intersection is valid
            if (intersectDistance > epsilon &&
                intersectDistance < objectDistance &&
                intersectDistance <= currentRayDistance) {

              objectDistance = intersectDistance;
              float xDistToObject = obj->getX() - startX;
              float yDistToObject = obj->getY() - startY;
              float distToObject = sqrt(xDistToObject * xDistToObject +
                                        yDistToObject * yDistToObject);
              objectDistance = distToObject;
              hitObject = obj;
              objectHit = true;

              // If object is hit, we need to continue to find wall behind it
              continueAfterObject = true;

              // Move ray origin to object hit point for continued tracing
              // This helps with precision for wall detection behind object
              float hitX = startX + rayDirX * objectDistance;
              float hitY = startY + rayDirY * objectDistance;

              // Adjust the DDA variables to continue from object hit point
              // We'll add a small epsilon to avoid re-hitting the same object
              float advance = epsilon * 2.0f;
              float newStartX = hitX + rayDirX * advance;
              float newStartY = hitY + rayDirY * advance;

              // Reset DDA variables from new position
              mapX = (int)newStartX;
              mapY = (int)newStartY;

              if (rayDirX < 0) {
                sideDistX = (newStartX - mapX) * deltaDistX;
              } else {
                sideDistX = (mapX + 1.0f - newStartX) * deltaDistX;
              }
              if (rayDirY < 0) {
                sideDistY = (newStartY - mapY) * deltaDistY;
              } else {
                sideDistY = (mapY + 1.0f - newStartY) * deltaDistY;
              }

              // Reset hit flag to continue tracing for wall
              hit = 0;
              steps = 0; // Reset step counter for wall tracing

              // Skip the rest of object checking since we found one
              break;
            }
          }
        }
      }
    }

    // If we're continuing after object hit or no object was hit, do normal DDA
    // step
    if (!objectHit || continueAfterObject) {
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
        wallDistance = viewDepth;
      } else if (this->map[mapY * this->mapWidth + mapX] == '#') {
        hit = 1;

        // Calculate distance to wall from original start position
        float distFromOriginal;
        if (side == 0) {
          distFromOriginal = (mapX - startX + (1 - stepX) / 2) / rayDirX;
        } else {
          distFromOriginal = (mapY - startY + (1 - stepY) / 2) / rayDirY;
        }

        wallDistance = distFromOriginal;

        if (wallDistance <= 0 || !std::isfinite(wallDistance)) {
          wallDistance = viewDepth;
        }

        // Check if wall is closer than object (shouldn't happen if object hit
        // first)
        if (objectHit && wallDistance < objectDistance) {
          // This means object detection was wrong or object is behind wall
          objectHit = false;
          hitObject = nullptr;
          objectDistance = viewDepth;
        }

        // Boundary detection (same as before)
        if (!objectHit) { // Only do boundary detection for direct wall hits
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
    }

    // If we've hit a wall after object, we can stop
    if (continueAfterObject && hit) {
      break;
    }

    // Safety check: if we've traced too far without hitting anything
    if (distanceToNextGrid > viewDepth) {
      break;
    }
  }

  // Determine final hit type and distances
  RayHitType hitResult;

  if (objectHit) {
    hitResult = RayHitType::OBJECT;
    // Ensure object distance is valid
    objectDistance = std::max(epsilon, std::min(viewDepth, objectDistance));

    // If we didn't hit a wall behind object, set wall distance to viewDepth
    if (!hit) {
      wallDistance = viewDepth;
    } else {
      wallDistance =
          std::max(objectDistance + epsilon, std::min(viewDepth, wallDistance));
    }
  } else if (hit) {
    if (boundary) {
      hitResult = RayHitType::BOUNDARY;
    } else {
      hitResult = RayHitType::WALL;
    }
    objectDistance = viewDepth; // No object hit
    wallDistance = std::max(epsilon, std::min(viewDepth, wallDistance));
  } else {
    hitResult = RayHitType::NONE;
    objectDistance = viewDepth;
    wallDistance = viewDepth;
  }

  // Return the double result
  return DoubleRayscastResult{.hitType = hitResult,
                              .distanceToMap = wallDistance,
                              .distanceToObject = objectDistance,
                              .hitObject = hitObject};
}

VectorRaycastResult
Map::castVectorRay(const float startX, const float startY, const float rayAngle,
                   const float viewDepth,
                   const std::vector<GameObject *> objects) {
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
  bool boundary = false;
  int side;
  float wallDistance = viewDepth;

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

  // Vector to store all object hits along the ray
  std::vector<std::pair<GameObject *, float>> objectHits;

  // Track which objects have been hit to avoid duplicates
  std::vector<GameObject *> hitObjects;

  // Current ray position for object checking
  float currentRayDistance = 0.0f;

  while (hit == 0 && steps < maxSteps) {
    steps++;

    // Calculate distance to next grid line
    float nextGridDistance = (sideDistX < sideDistY) ? sideDistX : sideDistY;
    bool willStepX = (sideDistX < sideDistY);

    // Check for objects in the current segment [currentRayDistance,
    // nextGridDistance]
    if (!objects.empty()) {
      for (auto *obj : objects) {
        // Skip if object has already been hit
        bool alreadyHit = false;
        for (auto hitObj : hitObjects) {
          if (hitObj == obj) {
            alreadyHit = true;
            break;
          }
        }
        if (alreadyHit)
          continue;

        // Check if object is in front of the ray
        float toObjX = obj->getX() - startX;
        float toObjY = obj->getY() - startY;
        float dotProduct = toObjX * rayDirX + toObjY * rayDirY;

        if (dotProduct <= epsilon)
          continue; // Object is behind

        // Check if object is within current segment
        if (dotProduct >= currentRayDistance &&
            dotProduct <= nextGridDistance + deltaDistX) {
          // Calculate perpendicular distance from ray to object center
          float perpDistance = fabs(toObjX * rayDirY - toObjY * rayDirX);

          if (perpDistance < obj->getRadius()) {
            // Ray hits the object!
            // Calculate actual intersection distance
            float intersectDistance =
                dotProduct - sqrt(obj->getRadius() * obj->getRadius() -
                                  perpDistance * perpDistance);

            // Ensure intersection is in front of ray and within current segment
            if (intersectDistance > epsilon &&
                intersectDistance >= currentRayDistance &&
                intersectDistance <= nextGridDistance + deltaDistX) {
              float xDistToObject = obj->getX() - startX;
              float yDistToObject = obj->getY() - startY;
              float distanceToObject = sqrt(xDistToObject * xDistToObject +
                                            yDistToObject * yDistToObject);
              intersectDistance = distanceToObject;
              // Add to object hits list
              objectHits.push_back(std::make_pair(obj, intersectDistance));
              hitObjects.push_back(obj);

              // Continue ray from just beyond the object (small epsilon)
              // Move ray origin to just past the object to continue tracing
              float advance = epsilon * 2.0f;
              float newStartX =
                  startX + rayDirX * (intersectDistance + advance);
              float newStartY =
                  startY + rayDirY * (intersectDistance + advance);

              // Check if we've moved into a wall
              int newMapX = (int)newStartX;
              int newMapY = (int)newStartY;

              if (newMapX < 0 || newMapX >= this->mapWidth || newMapY < 0 ||
                  newMapY >= this->mapHeight ||
                  this->map[newMapY * this->mapWidth + newMapX] == '#') {
                // Hit a wall immediately after object
                hit = 1;
                wallDistance = intersectDistance + advance;
                break;
              }

              // Continue ray tracing from new position
              // We need to restart the DDA from this new position
              // For simplicity, we'll continue with current DDA but adjust
              // distances Alternatively, we could recursively call
              // castVectorRay For now, we'll just continue and let the object
              // be transparent Objects behind this one will still be detected
            }
          }
        }
      }
    }

    // Step to next grid cell
    if (sideDistX < sideDistY) {
      sideDistX += deltaDistX;
      mapX += stepX;
      side = 0;
    } else {
      sideDistY += deltaDistY;
      mapY += stepY;
      side = 1;
    }

    currentRayDistance = nextGridDistance;

    // Check for wall hits
    if (mapX < 0 || mapX >= this->mapWidth || mapY < 0 ||
        mapY >= this->mapHeight) {
      hit = 1;
      wallDistance = viewDepth;
    } else if (this->map[mapY * this->mapWidth + mapX] == '#') {
      hit = 1;

      if (side == 0) {
        wallDistance = (mapX - startX + (1 - stepX) / 2) / rayDirX;
      } else {
        wallDistance = (mapY - startY + (1 - stepY) / 2) / rayDirY;
      }

      if (wallDistance <= 0 || !std::isfinite(wallDistance)) {
        wallDistance = viewDepth;
      }

      // Boundary detection (optional, can be skipped for this function)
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

  // Ensure wall distance is valid
  wallDistance = std::max(epsilon, std::min(viewDepth, wallDistance));

  // Sort object hits by distance (closest first)
  std::sort(objectHits.begin(), objectHits.end(),
            [](const std::pair<GameObject *, float> &a,
               const std::pair<GameObject *, float> &b) {
              return a.second < b.second;
            });

  // Filter out objects that are beyond the wall
  std::vector<std::pair<GameObject *, float>> filteredHits;
  for (const auto &hit : objectHits) {
    if (hit.second < wallDistance - epsilon) {
      filteredHits.push_back(hit);
    }
  }

  RayHitType hitResult;
  if (hit) {
    if (boundary) {
      hitResult = RayHitType::BOUNDARY;
    } else {
      hitResult = RayHitType::WALL;
    }
  } else {
    hitResult = RayHitType::NONE;
    wallDistance = viewDepth;
  }

  return VectorRaycastResult{.hitType = hitResult,
                             .distanceToMap = wallDistance,
                             .objectHits = filteredHits};
}