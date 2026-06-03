#include "parser.h"
#include "tinyxml2.h"
#include <iostream>

bool loadXML(const std::string &path, AppWindow &win, Camera &cam,
             std::vector<Model> &models) {
  tinyxml2::XMLDocument doc;

  if (doc.LoadFile(path.c_str()) != tinyxml2::XML_SUCCESS)
    return false;

  tinyxml2::XMLElement *world = doc.FirstChildElement("world");
  if (!world)
    return false;

  tinyxml2::XMLElement *window = world->FirstChildElement("window");
  if (window) {
    win.width = window->IntAttribute("width");
    win.height = window->IntAttribute("height");
  } else {
    win.width = 800;
    win.height = 800;
  }

  tinyxml2::XMLElement *camera = world->FirstChildElement("camera");
  if (camera) {
    auto p = camera->FirstChildElement("position");
    cam.px = p->FloatAttribute("x");
    cam.py = p->FloatAttribute("y");
    cam.pz = p->FloatAttribute("z");

    auto l = camera->FirstChildElement("lookAt");
    cam.lx = l->FloatAttribute("x");
    cam.ly = l->FloatAttribute("y");
    cam.lz = l->FloatAttribute("z");

    auto u = camera->FirstChildElement("up");
    cam.ux = u ? u->FloatAttribute("x") : 0.0f;
    cam.uy = u ? u->FloatAttribute("y") : 1.0f;
    cam.uz = u ? u->FloatAttribute("z") : 0.0f;

    auto pr = camera->FirstChildElement("projection");
    cam.fov = pr->FloatAttribute("fov");
    cam.near = pr->FloatAttribute("near");
    cam.far = pr->FloatAttribute("far");
  }

  tinyxml2::XMLElement *group = world->FirstChildElement("group");
  if (group) {
    tinyxml2::XMLElement *xmlModels = group->FirstChildElement("models");
    if (xmlModels) {
      for (auto *m = xmlModels->FirstChildElement("model"); m;
           m = m->NextSiblingElement("model")) {
        Model newModel;
        std::string fullPath =
            "../src/models/" + std::string(m->Attribute("file"));

        if (newModel.load(fullPath)) {
          models.push_back(newModel);
        }
      }
    }
  }

  return true;
}