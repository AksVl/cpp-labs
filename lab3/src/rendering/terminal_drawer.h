#pragma once

#include <vector>
#include <string>
#include <unistd.h> // for usleep
#include <sys/ioctl.h>
#include <unistd.h>
#include <utility>

class TerminalDrawer {
    private:
    int width;
    int height;
    int delay;
public:
    TerminalDrawer(int width, int height,int delay);
    int getWidth();
    int getHeight();
    void draw(std::vector<std::string> frame, float elapsed);
};