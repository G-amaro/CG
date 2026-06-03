#include "../include/model.hpp"
#include <fstream>
#include <iostream>

#include <GL/glew.h>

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
    vertexCount = numVertices;

    vertices.clear();
    for (int i = 0; i < numVertices; ++i) {
        Point p;
        if (!(file >> p.x >> p.y >> p.z)) break;
        vertices.push_back(p);
    }

    file.close();

    glGenBuffers(1, &bufferId);
    glBindBuffer(GL_ARRAY_BUFFER, bufferId);

    glBufferData(GL_ARRAY_BUFFER,
        sizeof(Point) * vertices.size(),
        vertices.data(),
        GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    return true;
}

void Model::draw() {
    if (vertexCount == 0) return;

    glEnableClientState(GL_VERTEX_ARRAY);

    glBindBuffer(GL_ARRAY_BUFFER, bufferId);

    glVertexPointer(3, GL_FLOAT, 0, 0);

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisableClientState(GL_VERTEX_ARRAY);
}