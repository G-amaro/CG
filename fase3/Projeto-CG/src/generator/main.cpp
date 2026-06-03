#define _USE_MATH_DEFINES
#include <math.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "../include/Point.hpp"

using namespace std;

void saveModel(const string& name, const vector<Point>& pts) {
    string path = "../models/" + name;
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

float bernstein(int i, float t) {
    if (i == 0) return pow(1-t, 3);
    if (i == 1) return 3 * t * pow(1-t, 2);
    if (i == 2) return 3 * pow(t, 2) * (1-t);
    if (i == 3) return pow(t, 3);
    return 0;
}

Point getBezierPoint(float u, float v, const vector<Point>& patchPoints) {
    Point p = { 0, 0, 0};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float b = bernstein(i, u) * bernstein(j, v);
            p.x += patchPoints[i * 4 + j].x * b;
            p.y += patchPoints[i * 4 + j].y * b;
            p.z += patchPoints[i * 4 + j].z * b;
        }
    }
    return p;
}

void generateBezier(const string& patchFile, int tessellation, const string& outFile) {
    string patchPath = "../patches/" + patchFile;
    ifstream file(patchPath);
    if (!file.is_open()) {
        cerr << "Can't open file " << patchFile << endl;
        return;
    }

    int numPatches;
    file >> numPatches;

    vector<vector<int>> patchIndices(numPatches, vector<int>(16));
    string line;
    for (int i = 0; i < numPatches; i++) {
        for (int j = 0; j < 16; j++) {
            char comma;
            file >> patchIndices[i][j];
            if (j<15) file >> comma;
        }
    }

    int numControlPoints;
    file >> numControlPoints;
    vector<Point> controlPoints(numControlPoints);
    for (int i = 0; i < numControlPoints; i++) {
        char comma;
        file >> controlPoints[i].x >> comma >> controlPoints[i].y >> comma >> controlPoints[i].z;

    }

    file.close();


    vector<Point> finalVertices;
    float step = 1.0f / tessellation;

    for (int p = 0; p < numPatches; p++) {
        vector<Point> currentPatchPoints(16);
        for (int i = 0; i<16; i++) {
            currentPatchPoints[i] = controlPoints[patchIndices[p][i]];
        }

        for (int i = 0; i< tessellation; i++) {
            for (int j = 0; j< tessellation; j++) {
                float u1 = i * step;
                float u2 = (i+1) * step;
                float v1 = j * step;
                float v2 = (j+1) * step;

                Point p1 = getBezierPoint(u1, v1, currentPatchPoints); //sup esq
                Point p2 = getBezierPoint(u1, v2, currentPatchPoints); //sup dir
                Point p3 = getBezierPoint(u2, v1, currentPatchPoints); //inf esq
                Point p4 = getBezierPoint(u2, v2, currentPatchPoints); //inf dir

                finalVertices.push_back(p1); finalVertices.push_back(p2); finalVertices.push_back(p3);
                finalVertices.push_back(p2); finalVertices.push_back(p4); finalVertices.push_back(p3);
            }
        }
    }

    saveModel(outFile, finalVertices);
    cout << "Modelo Bezier gerado com " << finalVertices.size() << " vertices" << endl;
}

int main(int argc, char** argv) {
    if (argc < 2) return 1;

    string type = argv[1];

    if (type == "plane" && argc == 5) generatePlane(stof(argv[2]), stoi(argv[3]), argv[4]);
    else if (type == "box" && argc == 5) generateBox(stof(argv[2]), stoi(argv[3]), argv[4]);
    else if (type == "sphere" && argc == 6) generateSphere(stof(argv[2]), stoi(argv[3]), stoi(argv[4]), argv[5]);
    else if (type == "cone" && argc == 7) generateCone(stof(argv[2]), stof(argv[3]), stoi(argv[4]), stoi(argv[5]), argv[6]);
    else if (type == "torus" && argc == 7) generateTorus(stof(argv[2]), stof(argv[3]), stoi(argv[4]), stoi(argv[5]), argv[6]);
    else if (type == "patch" && argc == 5) generateBezier(argv[2], stoi(argv[3]), argv[4]);
    return 0;
}