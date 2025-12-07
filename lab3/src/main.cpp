#include "context.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  string map_file_name = "mapfile.txt";
  Context context = Context(map_file_name);
  while (context.update() == RUNNING) {
    if (context.ifRestarted()) {
      context.loadContext(map_file_name);
      // *context = move(Context(map_file_name));
    }
  }
  return 0;
}