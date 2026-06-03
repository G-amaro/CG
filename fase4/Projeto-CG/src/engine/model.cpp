#include "../include/model.hpp"
#include <fstream>
#include <iostream>

#include <GL/glew.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

 
#include <IL/il.h>

bool Model::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Erro: Nao foi possivel abrir " << filename << std::endl;
        return false;
    }

    int numVertices;
    file >> numVertices;
    vertexCount = numVertices;

    vertices.clear();
    normals.clear();
    texCoords.clear();

    for (int i = 0; i < numVertices; ++i) {
         
        Point p;
        if (!(file >> p.x >> p.y >> p.z)) break;
        vertices.push_back(p);
    
        Normal n = {0.0f, 1.0f, 0.0f};
        file >> n.x >> n.y >> n.z;
        normals.push_back(n);

         
        TexCoord tc = {0.0f, 0.0f};
        file >> tc.u >> tc.v;
        texCoords.push_back(tc);
    }

    file.close();

     
    glGenBuffers(1, &vboVertices);
    glBindBuffer(GL_ARRAY_BUFFER, vboVertices);
    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(Point) * vertices.size(),
                 vertices.data(),
                 GL_STATIC_DRAW);
     
    glGenBuffers(1, &vboNormals);
    glBindBuffer(GL_ARRAY_BUFFER, vboNormals);
    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(Normal) * normals.size(),
                 normals.data(),
                 GL_STATIC_DRAW);

    glGenBuffers(1, &vboTexCoords);
    glBindBuffer(GL_ARRAY_BUFFER, vboTexCoords);
    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(TexCoord) * texCoords.size(),
                 texCoords.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return true;
}

bool Model::loadTexture(const std::string& filename) {
     
    ilInit();
     
    ilEnable(IL_ORIGIN_SET);
    ilOriginFunc(IL_ORIGIN_LOWER_LEFT);

    ILuint ilTex;
    ilGenImages(1, &ilTex);
    ilBindImage(ilTex);

    if (!ilLoadImage((ILstring)filename.c_str())) {
        std::cerr << "Erro: Nao foi possivel carregar textura " << filename << std::endl;
        ilDeleteImages(1, &ilTex);
        return false;
    }

     
    ilConvertImage(IL_RGBA, IL_UNSIGNED_BYTE);

    int tw = ilGetInteger(IL_IMAGE_WIDTH);
    int th = ilGetInteger(IL_IMAGE_HEIGHT);
    unsigned char* data = ilGetData();

     
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

     
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
     
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tw, th, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, data);

    glBindTexture(GL_TEXTURE_2D, 0);
    ilDeleteImages(1, &ilTex);

    return true;
}
 
void Model::draw() {
    if (vertexCount == 0) return;
 
    if (hasMaterial) {
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   material.diffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   material.ambient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  material.specular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  material.emissive);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, material.shininess);
    }
     
    if (textureId != 0) {
        glBindTexture(GL_TEXTURE_2D, textureId);
    }

     
    glEnableClientState(GL_VERTEX_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, vboVertices);
    glVertexPointer(3, GL_FLOAT, 0, 0);
 
    glEnableClientState(GL_NORMAL_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, vboNormals);
    glNormalPointer(GL_FLOAT, 0, 0);

     
     
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, vboTexCoords);
    glTexCoordPointer(2, GL_FLOAT, 0, 0);

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

     
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);

    if (textureId != 0) {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}