#ifndef MODEL_HPP
#define MODEL_HPP

#include <GL/glew.h>
#include <vector>
#include <string>
#include "Point.hpp"

class Model {
public:
    std::vector<Point> vertices;

    GLuint bufferId;
    int vertexCount;

    Model(): bufferId(0), vertexCount(0) {};

    bool load(const std::string& filename);
    void draw();
};

#endif