#pragma once
#include "direct_keyboard.h"
#include <string>
#include <vector>

typedef enum InputMethod { DIRECT_KEYBOARD } InputMethod;

typedef enum InputAction {
  MOVE_FORWARD,
  MOVE_BACKWARD,
  TURN_LEFT,
  TURN_RIGHT,
  TURN_FASTER,
  PAUSE,
  RESUME,
  QUIT,
  EMERGENCY_QUIT
} InputAction;

class Input {
public:
  InputAction name;
  bool isActive = false;
  unsigned short keyboard_binding;
  // other usigned short ..._binding if there are other input methods

  Input(InputAction name, unsigned short keyboard_binding) {
    this->name = name;
    this->keyboard_binding = keyboard_binding;
  }
};

class InputManager {
public:
  InputManager() {
    if (this->directKeyboard.isAvailable()) {
      this->inputMethod = DIRECT_KEYBOARD;
      // all inputs
      inputs.push_back(Input(InputAction::TURN_FASTER, KEY_LEFTSHIFT));
      inputs.push_back(Input(InputAction::MOVE_FORWARD, KEY_W));
      inputs.push_back(Input(InputAction::MOVE_BACKWARD, KEY_S));
      inputs.push_back(Input(InputAction::TURN_LEFT, KEY_A));
      inputs.push_back(Input(InputAction::TURN_RIGHT, KEY_D));
      inputs.push_back(Input(InputAction::PAUSE, KEY_ESC));
      inputs.push_back(Input(InputAction::QUIT, KEY_T));
    }
  }

  ~InputManager() {}

  bool checkForQuit();

  bool checkForPauseAndResume();

  std::vector<Input> getInput();

  void updateInput();

private:
  std::vector<Input> inputs;
  InputMethod inputMethod;
  DirectKeyboard directKeyboard;
};
