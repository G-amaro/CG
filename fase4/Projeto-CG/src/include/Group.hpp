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
    float time  = 0.0f;
    bool  align = false;
    std::vector<Point> curvePoints;
};
 
enum class LightType { POINT, DIRECTIONAL, SPOT };

struct Light {
    LightType type = LightType::POINT;
    float pos[4]  = {0,0,0,1};     
    float dir[3]  = {0,-1,0};      
    float cutoff  = 180.0f;        
    float exponent= 0.0f;          
};
  

class Group {
public:
    std::vector<Transform> transforms;
    std::vector<Model>     models;
    std::vector<Group>     subGroups;
    Group() {}
};

#endif