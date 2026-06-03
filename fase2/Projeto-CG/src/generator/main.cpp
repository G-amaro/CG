#define _USE_MATH_DEFINES
#include <math.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "../include/Point.hpp"

using namespace std;

void saveModel(const string& name, const vector<Point>& pts) {
    string path = "../src/models/" + name;
    ofstream f(path);

    if (f.is_open()) {
        f << pts.size() << "\n";
        for (const auto& p : pts) {
            f << p.x << " " << p.y << " " << p.z << "\n";
        }
        f.close();
    }
}

void generatePlane(float size, int div, const string& name) {
    vector<Point> pts;
    float start = -size / 2.0f;
    float delta = size / div;

    for (int i = 0; i < div; i++) {
        for (int j = 0; j < div; j++) {
            float x = start + i * delta;
            float z = start + j * delta;

            pts.push_back({x, 0, z}); 
            pts.push_back({x, 0, z + delta}); 
            pts.push_back({x + delta, 0, z + delta});

            pts.push_back({x, 0, z}); 
            pts.push_back({x + delta, 0, z + delta}); 
            pts.push_back({x + delta, 0, z});
        }
    }
    saveModel(name, pts);
}

void generateBox(float size, int div, const string& name) {
    vector<Point> pts;
    float start = -size / 2.0f;
    float delta = size / div;
    float d = size / 2.0f;

    for (int i = 0; i < div; i++) {
        for (int j = 0; j < div; j++) {
            float a = start + i * delta;
            float b = start + j * delta;

            pts.push_back({a, d, b}); pts.push_back({a, d, b + delta}); pts.push_back({a + delta, d, b + delta});
            pts.push_back({a, d, b}); pts.push_back({a + delta, d, b + delta}); pts.push_back({a + delta, d, b});
            
            pts.push_back({a, -d, b}); pts.push_back({a + delta, -d, b + delta}); pts.push_back({a, -d, b + delta});
            pts.push_back({a, -d, b}); pts.push_back({a + delta, -d, b}); pts.push_back({a + delta, -d, b + delta});

            pts.push_back({a, b, d}); pts.push_back({a + delta, b, d}); pts.push_back({a + delta, b + delta, d});
            pts.push_back({a, b, d}); pts.push_back({a + delta, b + delta, d}); pts.push_back({a, b + delta, d});

            pts.push_back({a, b, -d}); pts.push_back({a, b + delta, -d}); pts.push_back({a + delta, b + delta, -d});
            pts.push_back({a, b, -d}); pts.push_back({a + delta, b + delta, -d}); pts.push_back({a + delta, b, -d});

            pts.push_back({d, a, b}); pts.push_back({d, a + delta, b + delta}); pts.push_back({d, a, b + delta});
            pts.push_back({d, a, b}); pts.push_back({d, a + delta, b}); pts.push_back({d, a + delta, b + delta});

            pts.push_back({-d, a, b}); pts.push_back({-d, a, b + delta}); pts.push_back({-d, a + delta, b + delta});
            pts.push_back({-d, a, b}); pts.push_back({-d, a + delta, b + delta}); pts.push_back({-d, a + delta, b});
        }
    }
    saveModel(name, pts);
}

void generateSphere(float r, int sl, int st, const string& name) {
    vector<Point> pts;
    float da = (2.0f * M_PI) / sl;
    float db = M_PI / st;

    for (int i = 0; i < sl; i++) {
        for (int j = 0; j < st; j++) {
            float a = i * da;
            float b = -M_PI/2.0f + j * db;

            auto getP = [&](float alpha, float beta) -> Point {
                return { r * cos(beta) * sin(alpha), r * sin(beta), r * cos(beta) * cos(alpha) };
            };

            Point p1 = getP(a, b);
            Point p2 = getP(a + da, b);
            Point p3 = getP(a, b + db);
            Point p4 = getP(a + da, b + db);

            pts.push_back(p1); pts.push_back(p2); pts.push_back(p3);
            pts.push_back(p2); pts.push_back(p4); pts.push_back(p3);
        }
    }
    saveModel(name, pts);
}

void generateCone(float r, float h, int sl, int st, const string& name) {
    vector<Point> pts;
    float da = (2.0f * M_PI) / sl;
    float dh = h / st;

    for (int i = 0; i < sl; i++) {
        float a = i * da;

        pts.push_back({0, 0, 0});
        pts.push_back({r * sin(a + da), 0, r * cos(a + da)});
        pts.push_back({r * sin(a), 0, r * cos(a)});

        for (int j = 0; j < st; j++) {
            float h1 = j * dh, h2 = (j + 1) * dh;
            float r1 = r * (1.0f - h1 / h), r2 = r * (1.0f - h2 / h);

            Point p1 = {r1 * sin(a), h1, r1 * cos(a)}, p2 = {r1 * sin(a + da), h1, r1 * cos(a + da)},
                  p3 = {r2 * sin(a), h2, r2 * cos(a)}, p4 = {r2 * sin(a + da), h2, r2 * cos(a + da)};

            pts.push_back(p1); pts.push_back(p2); pts.push_back(p3);
            pts.push_back(p2); pts.push_back(p4); pts.push_back(p3);
        }
    }
    saveModel(name, pts);
}

void generateTorus(float R, float r, int slices, int stacks, const string& name) {
    vector<Point> pts;
    float deltaTheta = (2.0f * M_PI) / slices;
    float deltaPhi = (2.0f * M_PI) / stacks;

    for (int i = 0; i < slices; i++) {
        for (int j = 0; j < stacks; j++) {
            float theta1 = i * deltaTheta;
            float theta2 = (i + 1) * deltaTheta;
            float phi1 = j * deltaPhi;
            float phi2 = (j + 1) * deltaPhi;

            auto getP = [&](float t, float p) -> Point {
                return {
                    (R + r * cos(p)) * cos(t),
                    r * sin(p),
                    (R + r * cos(p)) * sin(t)
                };
            };

            Point p1 = getP(theta1, phi1);
            Point p2 = getP(theta2, phi1);
            Point p3 = getP(theta1, phi2);
            Point p4 = getP(theta2, phi2);

            pts.push_back(p1); pts.push_back(p2); pts.push_back(p3);
            pts.push_back(p2); pts.push_back(p4); pts.push_back(p3);
        }
    }
    saveModel(name, pts);
}

int main(int argc, char** argv) {
    if (argc < 2) return 1;

    string type = argv[1];

    if (type == "plane" && argc == 5) generatePlane(stof(argv[2]), stoi(argv[3]), argv[4]);
    else if (type == "box" && argc == 5) generateBox(stof(argv[2]), stoi(argv[3]), argv[4]);
    else if (type == "sphere" && argc == 6) generateSphere(stof(argv[2]), stoi(argv[3]), stoi(argv[4]), argv[5]);
    else if (type == "cone" && argc == 7) generateCone(stof(argv[2]), stof(argv[3]), stoi(argv[4]), stoi(argv[5]), argv[6]);
    else if (type == "torus" && argc == 7) generateTorus(stof(argv[2]), stof(argv[3]), stoi(argv[4]), stoi(argv[5]), argv[6]);
    return 0;
}