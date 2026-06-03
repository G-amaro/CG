#ifndef MODEL_HPP
#define MODEL_HPP

#include <GL/glew.h>
#include <vector>
#include <string>
#include "Point.hpp"
 
struct Material {
    float diffuse[4]  = {0.8f, 0.8f, 0.8f, 1.0f};
    float ambient[4]  = {0.2f, 0.2f, 0.2f, 1.0f};
    float specular[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float emissive[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float shininess   = 0.0f;
};

class Model {
public:
      
    std::vector<Point>    vertices;
    std::vector<Normal>   normals;      
    std::vector<TexCoord> texCoords;    

    GLuint vboVertices  = 0;
    GLuint vboNormals   = 0;    
    GLuint vboTexCoords = 0;    
    GLuint& bufferId = vboVertices;

    int vertexCount = 0;
  
    GLuint textureId  = 0;     
    Material material;
    bool hasMaterial  = false;

    Model() = default;

    bool load(const std::string& filename);
    void draw();
    bool loadTexture(const std::string& filename);
};

#endif