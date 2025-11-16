#include "input_manager.h"

std::vector<Input> InputManager::getInput() { return this->inputs; }

void InputManager::updateInput() {
  switch (this->inputMethod) {
  case DIRECT_KEYBOARD:
    this->directKeyboard.poll();
    for (int i = 0; i < this->inputs.size(); i++) {
      this->inputs[i].isActive =
          this->directKeyboard.isKeyPressed(this->inputs[i].keyboard_binding);
    }
    break;

  default:
    break;
  }
}

bool InputManager::checkForQuit() {
  if (this->inputMethod == DIRECT_KEYBOARD) {
    for (auto input : this->inputs) {
      if (input.name == InputAction::QUIT && input.isActive) {
        return true;
      }
    }
    if (this->directKeyboard.shouldQuit()) {
      return true;
    }
  }
  return false;
}

bool InputManager::checkForPauseAndResume() {
  if (this->inputMethod == DIRECT_KEYBOARD) {
    for (auto input : this->inputs) {
      if (input.name == InputAction::PAUSE && input.isActive) {
        return true;
      }
    }
  }
  return false;
}

