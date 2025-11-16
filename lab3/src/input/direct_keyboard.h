#pragma once
#include <unordered_set>
#include <cstddef>
#include <termios.h>

#define KEY_W 17
#define KEY_A 30
#define KEY_S 31
#define KEY_D 32
#define KEY_Q 8
#define KEY_T 9
#define KEY_ESC 1
#define KEY_ENTER 28
#define KEY_LEFTSHIFT 42

class DirectKeyboard {
private:
    int fd_;
    bool available_ = false;
    struct termios orig_termios_;
    std::unordered_set<unsigned short> pressed_keys_;

public:
    DirectKeyboard();
    ~DirectKeyboard();
    
    bool isAvailable() const;
    void poll();
    bool isKeyPressed(unsigned short linux_keycode) const;
    bool shouldQuit();
};