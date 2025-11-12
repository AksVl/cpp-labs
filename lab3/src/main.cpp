#include "rendering/env_renderer.h"
#include "rendering/terminal_drawer.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <csignal>
#include <fcntl.h>
#include <iostream>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include <unordered_set>

using namespace std;

// Direct keyboard access with proper key state tracking
class DirectKeyboard {
  int fd_;
  bool available_ = false;
  struct termios orig_termios_;
  unordered_set<unsigned short> pressed_keys_; // Tracks currently pressed keys

public:
  DirectKeyboard() {
    fd_ = -1;

    // Try common keyboard paths
    const char *paths[] = {
        "/dev/input/by-path/platform-i8042-serio-0-event-kbd",
        "/dev/input/event0",
        "/dev/input/event1",
        "/dev/input/event2",
        "/dev/input/event3",
        "/dev/input/event4"};

    for (const char *path : paths) {
      fd_ = open(path, O_RDONLY | O_NONBLOCK);
      if (fd_ >= 0)
        break;
    }

    if (fd_ >= 0) {
      available_ = true;
      pressed_keys_.clear();

      // Configure terminal for emergency exit
      tcgetattr(STDIN_FILENO, &orig_termios_);
      struct termios raw = orig_termios_;
      raw.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
      tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
      fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);
    } else {
      cerr << "Direct keyboard access unavailable. Using terminal input with "
              "possible delay.\n";
    }
  }

  ~DirectKeyboard() {
    if (available_) {
      close(fd_);
      tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios_);
    }
  }

  bool isAvailable() const { return available_; }

  // Call this ONCE per frame to update key states
  void poll() {
    if (!available_)
      return;

    input_event events[64];
    ssize_t bytes = read(fd_, events, sizeof(events));

    // Process ALL events to update key states
    for (ssize_t i = 0; i < bytes / static_cast<ssize_t>(sizeof(input_event));
         ++i) {
      if (events[i].type == EV_KEY) {
        switch (events[i].value) {
        case 1: // Key press
          pressed_keys_.insert(events[i].code);
          break;
        case 0: // Key release
          pressed_keys_.erase(events[i].code);
          break;
          // Ignore value=2 (auto-repeat) - we already know it's pressed
        }
      }
    }
  }

  // Check if key is CURRENTLY pressed (call after poll())
  bool isKeyPressed(unsigned short linux_keycode) const {
    return pressed_keys_.find(linux_keycode) != pressed_keys_.end();
  }

  // Emergency quit check (always available)
  bool shouldQuit() {
    char c;
    return (read(STDIN_FILENO, &c, 1) > 0 && (c == 'q' || c == 'Q' || c == 27));
  }
};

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
    usleep(16000);
  }

  return 0;
}