#include "input_manager.h"

std::vector<Input> InputManager::getInput() { return this->inputs; }

void InputManager::updateInput(float elapsedSec) {
  switch (this->inputMethod) {
  case DIRECT_KEYBOARD:
    this->directKeyboard.poll();
    for (int i = 0; i < this->inputs.size(); i++) {
      bool activityAllowed = true;
      if (this->inputs[i].allowHold == false) {
        if (this->inputs[i].pressTimer < DEFAULT_PRESS_DELAY) {
          this->inputs[i].pressTimer += elapsedSec;
          activityAllowed = false;
        } else {
          activityAllowed = true;
        }
      }
      this->inputs[i].isActive =
          this->directKeyboard.isKeyPressed(this->inputs[i].keyboard_binding) &&
          activityAllowed;
      if (this->inputs[i].isActive) {
        this->inputs[i].pressTimer = 0.0f;
      }
    }
    break;
    // case NCURSES_INPUT:
    //   ncursesInput.poll();
    //   for (int i = 0; i < this->inputs.size(); i++) {
    //     this->inputs[i].isActive =
    //         ncursesInput.isKeyPressed(this->inputs[i].keyboard_binding);
    //   }
    //   break;
    // default:
    //   break;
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
  // if (this->inputMethod == NCURSES_INPUT) {
  //   for (auto input : this->inputs) {
  //     if (input.name == InputAction::QUIT && input.isActive) {
  //       return true;
  //     }
  //   }
  //   if (this->ncursesInput.shouldQuit()) {
  //     return true;
  //   }
  // }
  return false;
}

bool InputManager::checkForPauseAndResume() {
  for (auto input : this->inputs) {
    if (input.name == InputAction::PAUSE && input.isActive) {
      return true;
    }
  }
  return false;
}

bool InputManager::checkForRestart() {
  for (auto input : this->inputs) {
    if (input.name == InputAction::RESTART && input.isActive) {
      return true;
    }
  }
  return false;
}