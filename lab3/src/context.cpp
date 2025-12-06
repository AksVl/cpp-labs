#include "context.h"
#include "objects/endpoint.h"
#include "objects/enemy.h"
#include "objects/player.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

#define GRADIENT " .-:*+=%#@"
#define GRADIENT1                                                              \
  "  "                                                                         \
  "`.-':_,^=;><+!rc*/"                                                         \
  "z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@"
#define GRADIENT2 " .,:;xX&@"

using namespace std;

Context::Context(string map_file_name)
    : envRenderer(0, 0, FOV, DEPTH),
      terminalDrawer(0, 0, DELAY_BETWEEN_DRAWER_FRAMES), inputManager(),
      map("", 0, 0, {0, 0, 0}, {0, 0, 0}), isPaused(false), hasEnded(false),
      elapsedSec(0.0f) {
  int screenWidth, screenHeight;
  TerminalDrawer::getTerminalSize(screenWidth, screenHeight);
  this->envRenderer = EnvRenderer(screenWidth, screenHeight, FOV, DEPTH);
  this->terminalDrawer =
      TerminalDrawer(screenWidth, screenHeight, DELAY_BETWEEN_DRAWER_FRAMES);
  this->terminalDrawer.setGradient(GRADIENT);
  this->map = this->readMapFromFile(map_file_name);
  this->objects = this->readObjectsFromFile(map_file_name);
  this->timepoint = chrono::high_resolution_clock::now();
}

Context::~Context() {}

Map Context::readMapFromFile(string map_file_name) {
  ifstream file_stream(map_file_name);
  string line;
  bool foundMapDataStart = false;
  while (getline(file_stream, line)) {
    if (line == "MAP:") {
      foundMapDataStart = true;
      break;
    }
  }
  if (!foundMapDataStart) {
    throw invalid_argument("map data not found");
  }
  int mapWidth, mapHeight;
  getline(file_stream, line);
  istringstream dim_stream(line);
  dim_stream >> mapWidth >> mapHeight;
  string mapData;
  for (int i = 0; i < mapHeight; i++) {
    getline(file_stream, line);
    mapData += line;
  }
  getline(file_stream, line);
  short R, G, B;
  istringstream wall_stream(line);
  string wall_label;
  wall_stream >> wall_label >> R >> G >> B;
  Color wallColor = {R, G, B};
  getline(file_stream, line);
  istringstream boundary_stream(line);
  string boundary_label;
  boundary_stream >> boundary_label >> R >> G >> B;
  Color boundaryColor = {R, G, B};
  Map map(mapData, mapWidth, mapHeight, wallColor, boundaryColor);
  return map;
}

vector<unique_ptr<GameObject>>
Context::readObjectsFromFile(string map_file_name) {
  ifstream file_stream(map_file_name);
  string line;
  bool foundObjectsDataStart = false;
  while (getline(file_stream, line)) {
    if (line == "OBJECTS:") {
      foundObjectsDataStart = true;
      break;
    }
  }
  if (!foundObjectsDataStart) {
    throw invalid_argument("objects data not found");
  }
  int objectsCount;
  getline(file_stream, line);
  istringstream count_stream(line);
  count_stream >> objectsCount;
  vector<unique_ptr<GameObject>> objects;
  for (int i = 0; i < objectsCount; i++) {
    getline(file_stream, line);
    string typeString;
    float x, y, angle, radius;
    int visible_int;
    short R, G, B;

    istringstream object_stream(line);
    object_stream >> typeString;
    if (typeString == "") {
      string x_label, y_label, angle_label, radius_label, visible_label,
          color_label;
      object_stream >> x_label >> x >> y_label >> y >> angle_label >> angle >>
          radius_label >> radius >> visible_label >> visible_int >>
          color_label >> R >> G >> B;
      Color color = {R, G, B};
      bool visible = (visible_int == 1);
    } else {
      string x_label, y_label, angle_label, radius_label, visible_label,
          color_label;
      object_stream >> x_label >> x >> y_label >> y >> angle_label >> angle;
    }
    if (typeString == "player") {
      objects.emplace_back(make_unique<Player>(x, y, angle));
    } else if (typeString == "enemy") {
      objects.emplace_back(make_unique<Enemy>(x, y, angle));
    } else if (typeString == "endpoint") {
      objects.emplace_back(make_unique<EndPoint>(x, y, angle));
    } else {
      throw invalid_argument("unknown object type");
    }
  }
  return objects;
}

bool Context::checkIfPositionAllowed(float x, float y) {
  return this->map.checkIfPositionIsWall(x, y);
}

void Context::addObject(unique_ptr<GameObject> object) {
  this->addedObjectsBuffer.emplace_back(move(object));
}

void Context::removeObject(GameObject *object) {
  this->removedObjectsBuffer.emplace_back(object);
}

void Context::applyObjectBuffers() {
  for (auto &object : this->addedObjectsBuffer) {
    this->objects.emplace_back(move(object));
  }
  this->addedObjectsBuffer.clear();
  for (auto &object : this->removedObjectsBuffer) {
    auto it = std::find_if(this->objects.begin(), this->objects.end(),
                           [object](const std::unique_ptr<GameObject> &ptr) {
                             return ptr.get() == object;
                           });
    if (it != this->objects.end()) {
      this->objects.erase(it);
    }
  }
  this->removedObjectsBuffer.clear();
}

void Context::endGame() {
  this->terminalDrawer.drawEndScreen(this->totalTime, this->fragCount);
  this->hasEnded = true;
}

RunningState Context::update() {
  if (this->hasEnded) {
    this->terminalDrawer.drawEndScreen(this->totalTime, this->fragCount);

    return NOT_RUNNING;
  }
  this->applyObjectBuffers();
  auto old_timepoint = this->timepoint;
  this->timepoint = chrono::system_clock::now();
  chrono::duration<float> elapsedTime = this->timepoint - old_timepoint;
  this->elapsedSec = elapsedTime.count();
  this->inputManager.updateInput(this->elapsedSec);
  if (this->inputManager.checkForQuit()) {
    return NOT_RUNNING;
  }
  if (this->inputManager.checkForPauseAndResume()) {
    this->isPaused = !this->isPaused;
    // cout << "PAUSED" << endl;
  }
  float viewX, viewY, viewAngle;
  int health;
  UIwindow ui;
  if (this->isPaused == false) {
    for (auto &object : this->objects) {
      object->update(this);
      if (object->getType() == PLAYER) {
        viewX = object->getX();
        viewY = object->getY();
        viewAngle = object->getAngle();
        Player *player = dynamic_cast<Player *>(object.get());
        health = player->getHealth();
      }
    }
    ui = this->terminalDrawer.constructInGameUI(health);
  } else {
    ui = this->terminalDrawer.constructPauseUI();
    // pause logic i guess
  }
  vector<GameObject *> rawObjects;
  for (auto &obj : objects) {
    rawObjects.push_back(obj.get());
    // string type;
    // switch (obj->getType()) {
    // case PLAYER:
    //   type = "player";
    //   break;
    // case ENEMY:
    //   type = "enemy";
    //   break;
    // case PROJECTILE:
    //   type = "projectile";
    //   break;
    // default:
    //   type = "unknown";
    // }
    // cout << type << " ";
  }
  // cout << endl;
  if (health <= 0) {
    this->terminalDrawer.drawGameOverScreen();
    return NOT_RUNNING;
  }
  Frame frame =
      this->envRenderer.render(viewX, viewY, viewAngle, this->map, rawObjects);
  this->terminalDrawer.drawWithUI(frame, this->elapsedSec, ui);
  this->totalTime += this->elapsedSec;
  return RUNNING;
}