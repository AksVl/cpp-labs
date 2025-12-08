#pragma once
#include "direct_keyboard.h"
#include <string>
#include <vector>

#define DEFAULT_PRESS_DELAY 0.15f

typedef enum InputMethod { DIRECT_KEYBOARD, NCURSES_INPUT } InputMethod;

typedef enum InputAction {
  MOVE_FORWARD,
  MOVE_BACKWARD,
  TURN_LEFT,
  TURN_RIGHT,
  TURN_SLOWER,
  SHOOT,
  PAUSE,
  RESTART,
  QUIT,
} InputAction;

class Input {
public:
  InputAction name;
  unsigned short keyboard_binding;
  bool isActive = false;
  bool allowHold;
  float pressTimer = DEFAULT_PRESS_DELAY;

  Input(InputAction name, unsigned short keyboard_binding) {
    this->name = name;
    this->keyboard_binding = keyboard_binding;
    this->allowHold = true;
  }

  Input(InputAction name, unsigned short keyboard_binding, bool allowHold) {
    this->name = name;
    this->keyboard_binding = keyboard_binding;
    this->allowHold = allowHold;
  }
};

class InputManager {
public:
  InputManager() {
    this->inputMethod = DIRECT_KEYBOARD;
    setupDirectInputs();
  }

  ~InputManager() {}

  bool checkForQuit();
  bool checkForRestart();
  bool checkForPauseAndResume();
  std::vector<Input> getInput();
  void updateInput(float elapsedSec);

private:
  void setupDirectInputs() {
    inputs.clear();
    inputs.push_back(Input(InputAction::TURN_SLOWER, KEY_LEFTSHIFT));
    inputs.push_back(Input(InputAction::MOVE_FORWARD, KEY_W));
    inputs.push_back(Input(InputAction::MOVE_BACKWARD, KEY_S));
    inputs.push_back(Input(InputAction::TURN_LEFT, KEY_A));
    inputs.push_back(Input(InputAction::TURN_RIGHT, KEY_D));
    inputs.push_back(Input(InputAction::SHOOT, KEY_SPACE));
    inputs.push_back(Input(InputAction::PAUSE, KEY_ESC, false));
    inputs.push_back(Input(InputAction::RESTART, KEY_R, false));
    inputs.push_back(Input(InputAction::QUIT, KEY_T));
  }

  DirectKeyboard directKeyboard;
  std::vector<Input> inputs;
  InputMethod inputMethod;
};