#include "../include/parser.hpp"
#include "tinyxml2.h"
#include <iostream>
#include <string>


void parseGroupNode(tinyxml2::XMLElement* xmlGroup, Group& myGroup) {
    if (!xmlGroup) return;

    tinyxml2::XMLElement* transformNode = xmlGroup->FirstChildElement("transform");
    if (transformNode) {
        for (auto* tNode = transformNode->FirstChildElement();
             tNode; tNode = tNode->NextSiblingElement()) {

            std::string tName = tNode->Name();
            Transform t;

            if (tName == "translate") {
                if (tNode->Attribute("time")) {
                    t.type  = TransformType::CATMULL_ROM;
                    t.time  = tNode->FloatAttribute("time");
                    t.align = tNode->BoolAttribute("align");
                    for (auto* pNode = tNode->FirstChildElement("point");
                         pNode; pNode = pNode->NextSiblingElement("point")) {
                        Point p;
                        p.x = pNode->FloatAttribute("x");
                        p.y = pNode->FloatAttribute("y");
                        p.z = pNode->FloatAttribute("z");
                        t.curvePoints.push_back(p);
                    }
                } else {
                    t.type = TransformType::TRANSLATE;
                    tNode->QueryFloatAttribute("x", &t.x);
                    tNode->QueryFloatAttribute("y", &t.y);
                    tNode->QueryFloatAttribute("z", &t.z);
                }
                myGroup.transforms.push_back(t);

            } else if (tName == "rotate") {
                t.type = TransformType::ROTATE;
                tNode->QueryFloatAttribute("x", &t.x);
                tNode->QueryFloatAttribute("y", &t.y);
                tNode->QueryFloatAttribute("z", &t.z);
                if (tNode->Attribute("time")) {
                    t.time  = tNode->FloatAttribute("time");
                    t.angle = 0.0f;
                } else {
                    tNode->QueryFloatAttribute("angle", &t.angle);
                    t.time = 0.0f;
                }
                myGroup.transforms.push_back(t);

            } else if (tName == "scale") {
                t.type = TransformType::SCALE;
                t.x = 1.0f; t.y = 1.0f; t.z = 1.0f;
                tNode->QueryFloatAttribute("x", &t.x);
                tNode->QueryFloatAttribute("y", &t.y);
                tNode->QueryFloatAttribute("z", &t.z);
                myGroup.transforms.push_back(t);
            }
        }
    }

    tinyxml2::XMLElement* xmlModels = xmlGroup->FirstChildElement("models");
    if (xmlModels) {
        for (auto* m = xmlModels->FirstChildElement("model");
             m; m = m->NextSiblingElement("model")) {

            Model newModel;
            std::string fullPath = "../models/" + std::string(m->Attribute("file"));

            if (!newModel.load(fullPath)) continue;

            tinyxml2::XMLElement* texNode = m->FirstChildElement("texture");
            if (texNode && texNode->Attribute("file")) {
                std::string texPath = "../textures/" + std::string(texNode->Attribute("file"));
                newModel.loadTexture(texPath);
            }

            tinyxml2::XMLElement* colorNode = m->FirstChildElement("color");
            if (colorNode) {
                newModel.hasMaterial = true;
                Material& mat = newModel.material;

                auto readRGBA = [](tinyxml2::XMLElement* node, float out[4]) {
                    if (!node) return;
                    out[0] = node->FloatAttribute("R") / 255.0f;
                    out[1] = node->FloatAttribute("G") / 255.0f;
                    out[2] = node->FloatAttribute("B") / 255.0f;
                    // A (alpha) é opcional; por omissão fica 1.0
                    out[3] = 1.0f;
                    node->QueryFloatAttribute("A", &out[3]);
                    out[3] /= (out[3] > 1.0f ? 255.0f : 1.0f);
                };

                readRGBA(colorNode->FirstChildElement("diffuse"),  mat.diffuse);
                readRGBA(colorNode->FirstChildElement("ambient"),  mat.ambient);
                readRGBA(colorNode->FirstChildElement("specular"), mat.specular);
                readRGBA(colorNode->FirstChildElement("emissive"), mat.emissive);

                tinyxml2::XMLElement* shNode = colorNode->FirstChildElement("shininess");
                if (shNode) mat.shininess = shNode->FloatAttribute("value");
            }

            myGroup.models.push_back(newModel);
        }
    }

    for (auto* childGroup = xmlGroup->FirstChildElement("group");
         childGroup; childGroup = childGroup->NextSiblingElement("group")) {
        Group newSubGroup;
        parseGroupNode(childGroup, newSubGroup);
        myGroup.subGroups.push_back(newSubGroup);
    }
}

static void parseLights(tinyxml2::XMLElement* lightsNode,
                        std::vector<Light>& lights) {
    if (!lightsNode) return;

    for (auto* lNode = lightsNode->FirstChildElement("light");
         lNode; lNode = lNode->NextSiblingElement("light")) {

        Light l;
        std::string type = lNode->Attribute("type") ? lNode->Attribute("type") : "point";

        if (type == "point") {
            l.type    = LightType::POINT;
            // w=1 indica posição (não direção) para glLightfv GL_POSITION
            l.pos[0]  = lNode->FloatAttribute("posx");
            l.pos[1]  = lNode->FloatAttribute("posy");
            l.pos[2]  = lNode->FloatAttribute("posz");
            l.pos[3]  = 1.0f;

        } else if (type == "directional") {
            l.type    = LightType::DIRECTIONAL;
            // w=0 indica direção infinita (luz direcional)
            l.pos[0]  = lNode->FloatAttribute("dirx");
            l.pos[1]  = lNode->FloatAttribute("diry");
            l.pos[2]  = lNode->FloatAttribute("dirz");
            l.pos[3]  = 0.0f;

        } else if (type == "spot") {
            l.type     = LightType::SPOT;
            l.pos[0]   = lNode->FloatAttribute("posx");
            l.pos[1]   = lNode->FloatAttribute("posy");
            l.pos[2]   = lNode->FloatAttribute("posz");
            l.pos[3]   = 1.0f;
            l.dir[0]   = lNode->FloatAttribute("dirx");
            l.dir[1]   = lNode->FloatAttribute("diry");
            l.dir[2]   = lNode->FloatAttribute("dirz");
            l.cutoff   = lNode->FloatAttribute("cutoff");
            l.exponent = lNode->FloatAttribute("exponent");
        }

        lights.push_back(l);
    }
}

bool loadXML(const std::string& path,
             AppWindow& win,
             Camera& cam,
             Group& rootGroup,
             std::vector<Light>& lights) {

    tinyxml2::XMLDocument doc;
    if (doc.LoadFile(path.c_str()) != tinyxml2::XML_SUCCESS) {
        std::cerr << "Erro: Nao foi possivel carregar " << path << std::endl;
        return false;
    }

    tinyxml2::XMLElement* world = doc.FirstChildElement("world");
    if (!world) return false;

    // ── Window ─────────────────────────────────────────────────────────────
    tinyxml2::XMLElement* window = world->FirstChildElement("window");
    if (window) {
        win.width  = window->IntAttribute("width");
        win.height = window->IntAttribute("height");
    } else {
        win.width = win.height = 800;
    }

    // ── Camera (sem alterações) ─────────────────────────────────────────────
    tinyxml2::XMLElement* camera = world->FirstChildElement("camera");
    if (camera) {
        auto p  = camera->FirstChildElement("position");
        cam.px  = p->FloatAttribute("x");
        cam.py  = p->FloatAttribute("y");
        cam.pz  = p->FloatAttribute("z");

        auto l  = camera->FirstChildElement("lookAt");
        cam.lx  = l->FloatAttribute("x");
        cam.ly  = l->FloatAttribute("y");
        cam.lz  = l->FloatAttribute("z");

        auto u  = camera->FirstChildElement("up");
        cam.ux  = u ? u->FloatAttribute("x") : 0.0f;
        cam.uy  = u ? u->FloatAttribute("y") : 1.0f;
        cam.uz  = u ? u->FloatAttribute("z") : 0.0f;

        auto pr = camera->FirstChildElement("projection");
        cam.fov  = pr->FloatAttribute("fov");
        cam.near = pr->FloatAttribute("near");
        cam.far  = pr->FloatAttribute("far");
    }

    // ── Luzes (Fase 4 — novo) ───────────────────────────────────────────────
    parseLights(world->FirstChildElement("lights"), lights);

    // ── Grupos ─────────────────────────────────────────────────────────────
    tinyxml2::XMLElement* group = world->FirstChildElement("group");
    if (group) parseGroupNode(group, rootGroup);

    return true;
}