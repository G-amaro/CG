#ifndef MODEL_HPP
#define MODEL_HPP

#include <vector>
#include <string>
#include "Point.hpp"

class Model {
public:
    std::vector<Point> vertices;
    bool load(const std::string& filename);
    void draw();
};

#endif