#include "../include/model.hpp"
#include <fstream>
#include <iostream>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

bool Model::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir o ficheiro " << filename << std::endl;
        return false;
    }

    int numVertices;
    file >> numVertices;

    vertices.clear();
    for (int i = 0; i < numVertices; ++i) {
        Point p;
        if (!(file >> p.x >> p.y >> p.z)) break;
        vertices.push_back(p);
    }

    file.close();
    return true;
}

void Model::draw() {
    glBegin(GL_TRIANGLES);
    for (const auto& p : vertices) {
        glVertex3f(p.x, p.y, p.z);
    }
    glEnd();
}