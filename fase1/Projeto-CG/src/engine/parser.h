#ifndef PARSER_H
#define PARSER_H

#include "model.h"
#include <string>
#include <vector>

struct AppWindow {
  int width, height;
};

struct Camera {
  float px, py, pz;
  float lx, ly, lz;
  float ux, uy, uz;
  float fov, near, far;
};

bool loadXML(const std::string &path, AppWindow &win, Camera &cam,
             std::vector<Model> &models);

#endif