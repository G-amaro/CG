#ifndef PARSER_HPP
#define PARSER_HPP

#include "model.hpp"
#include "Group.hpp"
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

// bool loadXML(const std::string &path, AppWindow &win, Camera &cam,std::vector<Model> &models);
bool loadXML(const std::string &path, AppWindow &win, Camera &cam, Group &rootGroup);

#endif