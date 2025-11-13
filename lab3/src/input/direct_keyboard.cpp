#include "direct_keyboard.h"
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <linux/input.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

// Linux key codes (from kernel headers)
// constexpr unsigned short KEY_W = 17;
// constexpr unsigned short KEY_A = 30;
// constexpr unsigned short KEY_S = 31;
// constexpr unsigned short KEY_D = 32;
// constexpr unsigned short KEY_ESC = 1;

DirectKeyboard::DirectKeyboard() : fd_(-1) {
  // Try common keyboard paths
  const char *paths[] = {"/dev/input/by-path/platform-i8042-serio-0-event-kbd",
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
    std::cerr << "Direct keyboard access unavailable. Using terminal input "
                 "with possible delay.\n";
  }
}

DirectKeyboard::~DirectKeyboard() {
  if (available_) {
    close(fd_);
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios_);
  }
}

bool DirectKeyboard::isAvailable() const { return available_; }

void DirectKeyboard::poll() {
  if (!available_)
    return;

  input_event events[64];
  ssize_t bytes = read(fd_, events, sizeof(events));

  for (ssize_t i = 0; i < bytes / static_cast<ssize_t>(sizeof(input_event));
       ++i) {
    if (events[i].type == EV_KEY) {
      switch (events[i].value) {
      case 1:
        pressed_keys_.insert(events[i].code);
        break; // Key press
      case 0:
        pressed_keys_.erase(events[i].code);
        break; // Key release
      }
    }
  }
}

bool DirectKeyboard::isKeyPressed(unsigned short linux_keycode) const {
  return pressed_keys_.find(linux_keycode) != pressed_keys_.end();
}

bool DirectKeyboard::shouldQuit() {
  char c;
  return (read(STDIN_FILENO, &c, 1) > 0 && (c == 'q' || c == 'Q' || c == 27));
}