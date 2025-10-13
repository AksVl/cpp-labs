#include "terminal_drawer.h"
#include <unistd.h>
#include <iostream>
#include <chrono>
#include <vector>
#include <string>

TerminalDrawer::TerminalDrawer(int width, int height, int delay) {
    this->width = width;
    this->height = height;
    this->delay = delay;
}

int TerminalDrawer::getWidth() {
    return width;
}

int TerminalDrawer::getHeight() {
    return height;
}

void TerminalDrawer::draw(std::vector<std::string> frame, float elapsed) {
    std::cout << "\033[2J\033[H";
    for (int i = 0; i < height; i++) {
        if (i < frame.size()) {
            std::string line = frame[i];
            if (line.length() > width) {
                std::cout << line.substr(0, width) ;
            } else {
                std::cout << line << std::string(width - line.length(), ' ') ;
            }
        } else {
            std::cout << std::string(width, ' ') ;
        }
    }

    std::cout.flush();
    usleep(this->delay - elapsed);
}
