#include "rendering/env_renderer.h"
#include "rendering/terminal_drawer.h"
#include "input/direct_keyboard.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>

using namespace std;

int main() {
  DirectKeyboard kb;
  bool use_direct_input = kb.isAvailable();

  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);
  screenHeight--;

  TerminalDrawer drawer(screenWidth, screenHeight, 16666);
  string gradient = " .-*:+=%@#";
  drawer.SetGradient(gradient);

  string map;
  map += "################";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "#...##....##...#";
  map += "#...##....##...#";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "#...##....##...#";
  map += "#...##....##...#";
  map += "#..............#";
  map += "#..............#";
  map += "#..............#";
  map += "################";

  int mapWidth = 16;
  int mapHeight = 16;
  float playerX = 8.0f;
  float playerY = 8.0f;
  float playerAngle = 0.0f;
  float FOV = 3.14159f / 4.0f;
  float Depth = 24.0f;
  bool running = true;

  auto tp1 = chrono::system_clock::now();

  while (running) {
    auto tp2 = chrono::system_clock::now();
    chrono::duration<float> elapsedTime = tp2 - tp1;
    tp1 = tp2;
    float elapsedSec = elapsedTime.count();

    // Emergency quit check
    if (kb.shouldQuit()) {
      running = false;
    }

    // CRITICAL: Poll keyboard ONCE per frame to update all key states
    kb.poll();

    float moveSpeed = 4.0f * elapsedSec;
    float rotSpeed = 1.2f * elapsedSec;

    if (use_direct_input) {
      // All keys work continuously when held
      if (kb.isKeyPressed(KEY_W)) {
        playerX += sinf(playerAngle) * moveSpeed;
        playerY += cosf(playerAngle) * moveSpeed;
        if (map[(int)playerX * mapWidth + (int)playerY] == '#') {
          playerX -= sinf(playerAngle) * moveSpeed;
          playerY -= cosf(playerAngle) * moveSpeed;
        }
      }
      if (kb.isKeyPressed(KEY_S)) {
        playerX -= sinf(playerAngle) * moveSpeed;
        playerY -= cosf(playerAngle) * moveSpeed;
        if (map[(int)playerX * mapWidth + (int)playerY] == '#') {
          playerX += sinf(playerAngle) * moveSpeed;
          playerY += cosf(playerAngle) * moveSpeed;
        }
      }
      if (kb.isKeyPressed(KEY_A)) {
        playerAngle -= rotSpeed;
      }
      if (kb.isKeyPressed(KEY_D)) {
        playerAngle += rotSpeed;
      }
    } else {
      // Fallback terminal input
      char key;
      while (read(STDIN_FILENO, &key, 1) > 0) {
        if (key == 'w' || key == 'W') {
          playerX += sinf(playerAngle) * moveSpeed * 0.5f;
          playerY += cosf(playerAngle) * moveSpeed * 0.5f;
        }
        if (key == 's' || key == 'S') {
          playerX -= sinf(playerAngle) * moveSpeed * 0.5f;
          playerY -= cosf(playerAngle) * moveSpeed * 0.5f;
        }
        if (key == 'a' || key == 'A') {
          playerAngle -= rotSpeed * 0.5f;
        }
        if (key == 'd' || key == 'D') {
          playerAngle += rotSpeed * 0.5f;
        }
      }
    }

    // Boundary checks
    playerX = max(0.5f, min(15.5f, playerX));
    playerY = max(0.5f, min(15.5f, playerY));

    // Render frame
    EnvRenderer renderer(screenWidth, screenHeight, FOV, Depth);
    Frame frameMatrix =
        renderer.renderEnv(map, 16, 16, playerX, playerY, playerAngle);
    drawer.draw(frameMatrix, elapsedSec);

    // Frame pacing (~60 FPS)
    usleep(1600);
  }

  return 0;
}