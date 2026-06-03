#include "../include/parser.hpp"
#include "tinyxml2.h"
#include <iostream>

void parseGroupNode(tinyxml2::XMLElement *xmlGroup, Group &myGroup) {
    if (!xmlGroup) return;

    tinyxml2::XMLElement *transformNode = xmlGroup->FirstChildElement("transform");
    if (transformNode) {

        for (tinyxml2::XMLElement *tNode = transformNode->FirstChildElement(); tNode; tNode = tNode->NextSiblingElement()) {
            std::string tName = tNode->Name();
            Transform t;

            if (tName == "translate") {
                if (tNode->Attribute("time")) {
                    t.type = TransformType::CATMULL_ROM;
                    t.time = tNode->FloatAttribute("time");
                    t.align = tNode->BoolAttribute("align");

                    for (auto *pNode = tNode->FirstChildElement("point"); pNode; pNode = pNode->NextSiblingElement("point")) {
                        Point p;
                        p.x = pNode->FloatAttribute("x");
                        p.y = pNode->FloatAttribute("y");
                        p.z = pNode->FloatAttribute("z");
                        t.curvePoints.push_back(p);
                    }
                }else {
                    t.type = TransformType::TRANSLATE;
                    t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
                    tNode->QueryFloatAttribute("x", &t.x);
                    tNode->QueryFloatAttribute("y", &t.y);
                    tNode->QueryFloatAttribute("z", &t.z);

                }
                myGroup.transforms.push_back(t);

            } 
            else if (tName == "rotate") {
                t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
                tNode->QueryFloatAttribute("x", &t.x);
                tNode->QueryFloatAttribute("y", &t.y);
                tNode->QueryFloatAttribute("z", &t.z);
                t.type = TransformType::ROTATE;

                if (tNode->Attribute("time")) {
                    t.time = tNode->FloatAttribute("time");
                    t.angle = 0.0f;
                }else {
                    tNode->QueryFloatAttribute("angle", &t.angle);
                    t.time = 0.0f;
                }


                myGroup.transforms.push_back(t);
            } 
            else if (tName == "scale") {
                t.type = TransformType::SCALE;
                t.x = 1.0f; t.y = 1.0f; t.z = 1.0f;
                tNode->QueryFloatAttribute("x", &t.x);
                tNode->QueryFloatAttribute("y", &t.y);
                tNode->QueryFloatAttribute("z", &t.z);
                myGroup.transforms.push_back(t);
            }
        }
    }

    tinyxml2::XMLElement *xmlModels = xmlGroup->FirstChildElement("models");
    if (xmlModels) {
        for (auto *m = xmlModels->FirstChildElement("model"); m; m = m->NextSiblingElement("model")) {
            Model newModel;
            std::string fullPath = "../models/" + std::string(m->Attribute("file"));

            if (newModel.load(fullPath)) {
                myGroup.models.push_back(newModel);
            }
        }
    }

    for (tinyxml2::XMLElement *childGroup = xmlGroup->FirstChildElement("group"); childGroup; childGroup = childGroup->NextSiblingElement("group")) {
        Group newSubGroup;
        parseGroupNode(childGroup, newSubGroup);
        myGroup.subGroups.push_back(newSubGroup);
    }
}

bool loadXML(const std::string &path, AppWindow &win, Camera &cam, Group &rootGroup) {
    tinyxml2::XMLDocument doc;

    if (doc.LoadFile(path.c_str()) != tinyxml2::XML_SUCCESS) {
        std::cerr << "Erro: Nao foi possivel carregar o ficheiro XML: " << path << std::endl;
        return false;
    }

    tinyxml2::XMLElement *world = doc.FirstChildElement("world");
    if (!world) return false;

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
        cam.px = p->FloatAttribute("x"); cam.py = p->FloatAttribute("y"); cam.pz = p->FloatAttribute("z");

        auto l = camera->FirstChildElement("lookAt");
        cam.lx = l->FloatAttribute("x"); cam.ly = l->FloatAttribute("y"); cam.lz = l->FloatAttribute("z");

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
        parseGroupNode(group, rootGroup);
    }

    return true;
}