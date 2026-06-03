#ifndef GROUP_HPP
#define GROUP_HPP

#include <vector>
#include <string>
#include "model.hpp"

enum class TransformType {
    TRANSLATE,
    ROTATE,
    SCALE,
    CATMULL_ROM
};

struct Transform {
    TransformType type;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float angle = 0.0f;

    float time = 0.0f;
    bool align =false;
    std::vector<Point> curvePoints;
};

class Group {
public:
    std::vector<Transform> transforms;

    std::vector<Model> models;

    std::vector<Group> subGroups;

    Group() {}
};

#endif