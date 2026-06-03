#ifndef MODEL_H
#define MODEL_H

#include <vector>
#include <string>
#include "../common/Point.h"

class Model {
public:
    std::vector<Point> vertices;
    bool load(const std::string& filename);
    void draw();
};

#endif