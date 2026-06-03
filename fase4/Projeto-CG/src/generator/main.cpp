#define _USE_MATH_DEFINES
#include <math.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "../include/Point.hpp"
using namespace std;
struct Vertex {
    float px, py, pz; 
    float nx, ny, nz; 
    float u,  v;      
};
void saveModel(const string& name, const vector<Vertex>& verts) {
    string path = "../models/" + name;
    ofstream f(path);
    if (!f.is_open()) { cerr << "Erro ao abrir " << path << endl; return; }
    f << verts.size() << "\n";
    for (const auto& v : verts) {
        f << v.px << " " << v.py << " " << v.pz << "\n"; 
        f << v.nx << " " << v.ny << " " << v.nz << "\n"; 
        f << v.u  << " " << v.v  << "\n";                 
    }
    f.close();
}
void generatePlane(float size, int div, const string& name) {
    vector<Vertex> verts;
    float start = -size / 2.0f;
    float delta = size / div;
    for (int i = 0; i < div; i++) {
        for (int j = 0; j < div; j++) {
            float x0 = start + i * delta,  x1 = x0 + delta;
            float z0 = start + j * delta,  z1 = z0 + delta;
            float u0 = (float)i / div,   u1 = (float)(i+1) / div;
            float v0 = (float)j / div,   v1 = (float)(j+1) / div;
            verts.push_back({x0,0,z0, 0,1,0, u0,v0});
            verts.push_back({x0,0,z1, 0,1,0, u0,v1});
            verts.push_back({x1,0,z1, 0,1,0, u1,v1});
            verts.push_back({x0,0,z0, 0,1,0, u0,v0});
            verts.push_back({x1,0,z1, 0,1,0, u1,v1});
            verts.push_back({x1,0,z0, 0,1,0, u1,v0});
        }
    }
    saveModel(name, verts);
}
void generateBox(float size, int div, const string& name) {
    vector<Vertex> verts;
    float d = size / 2.0f;
    auto addQuad = [&](
        Vertex P00, Vertex P10, Vertex P01, Vertex P11)
    {
        verts.push_back(P00);
        verts.push_back(P10);
        verts.push_back(P01);
        verts.push_back(P10);
        verts.push_back(P11);
        verts.push_back(P01);
    };
    float step = size / div;
    for (int i = 0; i < div; i++) {
        for (int j = 0; j < div; j++) {
            float u0 = (float) i    / div;
            float u1 = (float)(i+1) / div;
            float v0 = (float) j    / div;
            float v1 = (float)(j+1) / div;
            float a0 = -d + i * step;
            float a1 = a0 + step;
            float b0 = -d + j * step;
            float b1 = b0 + step;
            addQuad(
                {a0, d, b0,  0,1,0,  u0,v0},
                {a0, d, b1,  0,1,0,  u0,v1},
                {a1, d, b0,  0,1,0,  u1,v0},
                {a1, d, b1,  0,1,0,  u1,v1}
            );
            addQuad(
                {a0,-d, b1,  0,-1,0,  u0,v0},
                {a0,-d, b0,  0,-1,0,  u0,v1},
                {a1,-d, b1,  0,-1,0,  u1,v0},
                {a1,-d, b0,  0,-1,0,  u1,v1}
            );
            addQuad(
                {a0, b0, d,  0,0,1,  u0,v0},
                {a1, b0, d,  0,0,1,  u1,v0},
                {a0, b1, d,  0,0,1,  u0,v1},
                {a1, b1, d,  0,0,1,  u1,v1} 
            );
            addQuad(
                {a1, b0,-d,  0,0,-1,  u0,v0},
                {a0, b0,-d,  0,0,-1,  u1,v0},
                {a1, b1,-d,  0,0,-1,  u0,v1},
                {a0, b1,-d,  0,0,-1,  u1,v1}
            );
            addQuad(
                {d, b0, a1,  1,0,0,  u0,v0},
                {d, b0, a0,  1,0,0,  u1,v0},
                {d, b1, a1,  1,0,0,  u0,v1},
                {d, b1, a0,  1,0,0,  u1,v1}
            );
            addQuad(
                {-d, b0, a0,  -1,0,0,  u0,v0},
                {-d, b0, a1,  -1,0,0,  u1,v0},
                {-d, b1, a0,  -1,0,0,  u0,v1},
                {-d, b1, a1,  -1,0,0,  u1,v1}
            );
        }
    }
    saveModel(name, verts);
}
void generateSphere(float r, int sl, int st, const string& name) {
    vector<Vertex> verts;
    float da = (2.0f * M_PI) / sl;
    float db = M_PI / st;
    auto V = [&](float a, float b) -> Vertex {
        float px = r * cosf(b) * sinf(a);
        float py = r * sinf(b);
        float pz = r * cosf(b) * cosf(a);
        float nx = cosf(b) * sinf(a);
        float ny = sinf(b);
        float nz = cosf(b) * cosf(a);
        float u  = a / (2.0f * M_PI);
        float v  = (b + M_PI / 2.0f) / M_PI;
        return {px,py,pz, nx,ny,nz, u,v};
    };
    for (int i = 0; i < sl; i++) {
        for (int j = 0; j < st; j++) {
            float a  = i * da,  a1 = a  + da;
            float b  = -M_PI/2.0f + j * db;
            float b1 = b + db;
            verts.push_back(V(a,  b ));
            verts.push_back(V(a1, b ));
            verts.push_back(V(a,  b1));
            verts.push_back(V(a1, b ));
            verts.push_back(V(a1, b1));
            verts.push_back(V(a,  b1));
        }
    }
    saveModel(name, verts);
}
void generateCone(float r, float h, int sl, int st, const string& name) {
    vector<Vertex> verts;
    float da = (2.0f * M_PI) / sl;
    float dh = h / st;
    float phi = atan2f(r, h);
    float sinPhi = sinf(phi);
    float cosPhi = cosf(phi);
    for (int i = 0; i < sl; i++) {
        float a  = i * da;
        float a1 = a + da;
        verts.push_back({0,0,0,  0,-1,0,  0.5f,0.5f});
        verts.push_back({r*sinf(a1),0,r*cosf(a1),  0,-1,0,
                         0.5f+0.5f*sinf(a1), 0.5f+0.5f*cosf(a1)});
        verts.push_back({r*sinf(a), 0,r*cosf(a),   0,-1,0,
                         0.5f+0.5f*sinf(a),  0.5f+0.5f*cosf(a)});
        for (int j = 0; j < st; j++) {
            float h1 = j * dh,       h2 = h1 + dh;
            float r1 = r*(1-h1/h),   r2 = r*(1-h2/h);

            float v1 = (float)j/st,  v2 = (float)(j+1)/st;
            float u0 = a /(2*M_PI),  u1 = a1/(2*M_PI);

            Vertex P00 = {r1*sinf(a), h1,r1*cosf(a),
                          cosPhi*sinf(a), sinPhi,cosPhi*cosf(a), u0,v1};
            Vertex P10 = {r1*sinf(a1),h1,r1*cosf(a1),
                          cosPhi*sinf(a1),sinPhi,cosPhi*cosf(a1),u1,v1};
            Vertex P01 = {r2*sinf(a), h2,r2*cosf(a),
                          cosPhi*sinf(a), sinPhi,cosPhi*cosf(a), u0,v2};
            Vertex P11 = {r2*sinf(a1),h2,r2*cosf(a1),
                          cosPhi*sinf(a1),sinPhi,cosPhi*cosf(a1),u1,v2};
                          
            verts.push_back(P00); verts.push_back(P10); verts.push_back(P01);
            verts.push_back(P10); verts.push_back(P11); verts.push_back(P01);
        }
    }
    saveModel(name, verts);
}
void generateTorus(float R, float r, int sl, int st, const string& name) {
    vector<Vertex> verts;
    float dt = (2.0f * M_PI) / sl;
    float dp = (2.0f * M_PI) / st;
    auto V = [&](float theta, float phi) -> Vertex {
        float px = (R + r*cosf(phi)) * cosf(theta);
        float py = r * sinf(phi);
        float pz = (R + r*cosf(phi)) * sinf(theta);
        float nx = cosf(phi)*cosf(theta);
        float ny = sinf(phi);
        float nz = cosf(phi)*sinf(theta);
        float u = phi   / (2.0f*M_PI); 
        float v = theta / (2.0f*M_PI); 
        return {px,py,pz, nx,ny,nz, u,v};
    };
    for (int i = 0; i < sl; i++) {
        for (int j = 0; j < st; j++) {
            float t0=i*dt, t1=t0+dt;
            float p0=j*dp, p1=p0+dp;
            verts.push_back(V(t0,p0)); verts.push_back(V(t1,p0)); verts.push_back(V(t0,p1));
            verts.push_back(V(t1,p0)); verts.push_back(V(t1,p1)); verts.push_back(V(t0,p1));
        }
    }
    saveModel(name, verts);
}
void bernstein(float t, float B[4]) {
    float mt = 1.0f - t;
    B[0] = mt*mt*mt;
    B[1] = 3*t*mt*mt;
    B[2] = 3*t*t*mt;
    B[3] = t*t*t;
}
void dBernstein(float t, float dB[4]) {
    float mt = 1.0f - t;
    dB[0] = -3*mt*mt;
    dB[1] =  3*mt*mt - 6*t*mt;
    dB[2] =  6*t*mt  - 3*t*t;
    dB[3] =  3*t*t;
}
void evalPatch(const vector<Point>& cp16,
               float u, float v,
               float pos[3], float dU[3], float dV[3]) {
    float Bu[4], Bv[4], dBu[4], dBv[4];
    bernstein(u,  Bu);  bernstein(v,  Bv);
    dBernstein(u, dBu); dBernstein(v, dBv);
    for (int k = 0; k < 3; k++) pos[k] = dU[k] = dV[k] = 0.0f;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            const Point& p = cp16[i*4+j];
            float coords[3] = {p.x, p.y, p.z};
            for (int k = 0; k < 3; k++) {
                pos[k] += Bv[i]  * Bu[j]  * coords[k];
                dU[k]  += Bv[i]  * dBu[j] * coords[k];
                dV[k]  += dBv[i] * Bu[j]  * coords[k];
            }
        }
    }
}
void crossNorm(float* a, float* b, float* res) {
    res[0] = a[1]*b[2] - a[2]*b[1];
    res[1] = a[2]*b[0] - a[0]*b[2];
    res[2] = a[0]*b[1] - a[1]*b[0];
    float l = sqrtf(res[0]*res[0]+res[1]*res[1]+res[2]*res[2]);
    if (l > 1e-6f) { res[0]/=l; res[1]/=l; res[2]/=l; }
    else            { res[0]=0; res[1]=1; res[2]=0; }
}
void generateBezier(const string& patchFile, int tess, const string& outFile) {
    string patchPath = "../patches/" + patchFile;
    ifstream file(patchPath);
    if (!file.is_open()) { cerr << "Nao abre " << patchFile << endl; return; }
    int numPatches;
    file >> numPatches;
    vector<vector<int>> patchIdx(numPatches, vector<int>(16));
    for (int i = 0; i < numPatches; i++) {
        for (int j = 0; j < 16; j++) {
            char comma;
            file >> patchIdx[i][j];
            if (j < 15) file >> comma;
        }
    }
    int numCP;
    file >> numCP;
    vector<Point> cp(numCP);
    for (int i = 0; i < numCP; i++) {
        char comma;
        file >> cp[i].x >> comma >> cp[i].y >> comma >> cp[i].z;
    }
    file.close();
    vector<Vertex> verts;
    float step = 1.0f / tess;
    for (int p = 0; p < numPatches; p++) {
        vector<Point> cp16(16);
        for (int k = 0; k < 16; k++) cp16[k] = cp[patchIdx[p][k]];
        auto V = [&](float u, float v) -> Vertex {
            float pos[3], dU[3], dV[3], N[3];
            evalPatch(cp16, u, v, pos, dU, dV);
            crossNorm(dV, dU, N);
            return {pos[0],pos[1],pos[2], N[0],N[1],N[2], u,v};
        };
        for (int i = 0; i < tess; i++) {
            for (int j = 0; j < tess; j++) {
                float u0=i*step, u1=u0+step;
                float v0=j*step, v1=v0+step;
                verts.push_back(V(u0,v0)); verts.push_back(V(u0,v1)); verts.push_back(V(u1,v0));
                verts.push_back(V(u0,v1)); verts.push_back(V(u1,v1)); verts.push_back(V(u1,v0));
            }
        }
    }
    saveModel(outFile, verts);
    cout << "Bezier: " << verts.size() << " vertices gerados." << endl;
}
int main(int argc, char** argv) {
    if (argc < 2) return 1;
    string type = argv[1];
    if      (type=="plane"  && argc==5) generatePlane (stof(argv[2]), stoi(argv[3]), argv[4]);
    else if (type=="box"    && argc==5) generateBox   (stof(argv[2]), stoi(argv[3]), argv[4]);
    else if (type=="sphere" && argc==6) generateSphere(stof(argv[2]), stoi(argv[3]), stoi(argv[4]), argv[5]);
    else if (type=="cone"   && argc==7) generateCone  (stof(argv[2]), stof(argv[3]), stoi(argv[4]), stoi(argv[5]), argv[6]);
    else if (type=="torus"  && argc==7) generateTorus (stof(argv[2]), stof(argv[3]), stoi(argv[4]), stoi(argv[5]), argv[6]);
    else if (type=="patch"  && argc==5) generateBezier(argv[2], stoi(argv[3]), argv[4]);
    else cerr << "Uso incorreto." << endl;
    return 0;
}