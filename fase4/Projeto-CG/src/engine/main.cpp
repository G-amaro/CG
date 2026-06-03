#include <GL/glew.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include "../include/model.hpp"
#include "../include/parser.hpp"
#include "../include/Group.hpp"
#include <math.h>
#include <vector>
#include <stdio.h>

// ─────────────────────────────────────────────────────────────────────────────
//  Estado global
// ─────────────────────────────────────────────────────────────────────────────
AppWindow          win;
Camera             cam;
Group              sceneRoot;
std::vector<Light> lights;

// ── Flags de visualização
bool showAxes    = true;
bool showCurves  = true;
bool showNormals = false;

// ── Pausa
bool  animPaused      = false;
float animAccumulated = 0.0f;
int   animResumeTime  = 0;

float sceneTime() {
    if (animPaused) return animAccumulated;
    return animAccumulated + (glutGet(GLUT_ELAPSED_TIME) - animResumeTime) / 1000.0f;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Câmara — dois modos
//  SPHERICAL: órbita em torno da origem com coordenadas polares
//  FREE:      câmara livre tipo FPS
// ─────────────────────────────────────────────────────────────────────────────
enum CameraMode { SPHERICAL, FREE };
CameraMode camMode = SPHERICAL;

// Modo SPHERICAL
float sphRadius = 20.0f;
float sphAlpha  = 0.0f;
float sphBeta   = 0.3f;

// Modo FREE
float freeX = 0, freeY = 5, freeZ = 20;
float lookYaw   = 0.0f;
float lookPitch = 0.0f;
float freeMoveSpeed = 1.0f;

// posição e lookat calculados em renderScene
float camX, camY, camZ;
float camLX, camLY, camLZ;

// ── Rato
int  mouseLastX = 0, mouseLastY = 0;
bool mouseLeftDown = false;

// ── FPS
int timebase = 0, frame = 0;

// ─────────────────────────────────────────────────────────────────────────────
//  Utilitários
// ─────────────────────────────────────────────────────────────────────────────
void cross(float* a, float* b, float* res) {
    res[0] = a[1]*b[2] - a[2]*b[1];
    res[1] = a[2]*b[0] - a[0]*b[2];
    res[2] = a[0]*b[1] - a[1]*b[0];
}

void normalize(float* a) {
    float l = sqrtf(a[0]*a[0] + a[1]*a[1] + a[2]*a[2]);
    if (l < 1e-6f) return;
    a[0] /= l; a[1] /= l; a[2] /= l;
}

void buildRotMatrix(float* x, float* y, float* z, float* m) {
    m[0]  = x[0]; m[1]  = x[1]; m[2]  = x[2]; m[3]  = 0;
    m[4]  = y[0]; m[5]  = y[1]; m[6]  = y[2]; m[7]  = 0;
    m[8]  = z[0]; m[9]  = z[1]; m[10] = z[2]; m[11] = 0;
    m[12] = 0;    m[13] = 0;    m[14] = 0;    m[15] = 1;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Catmull-Rom
// ─────────────────────────────────────────────────────────────────────────────
void getCatmullRomPoint(float t, float* p0, float* p1, float* p2, float* p3, float* pos, float* deriv) {
    float m[4][4] = {
        {-0.5f,  1.5f, -1.5f,  0.5f},
        { 1.0f, -2.5f,  2.0f, -0.5f},
        {-0.5f,  0,     0.5f,  0   },
        { 0,     1,     0,     0   }
    };
    for (int i = 0; i < 3; i++) {
        float p[4] = {p0[i], p1[i], p2[i], p3[i]};
        float a[4] = {0, 0, 0, 0};
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                a[j] += m[j][k] * p[k];
        pos[i]   = a[0]*t*t*t + a[1]*t*t + a[2]*t + a[3];
        deriv[i] = 3*a[0]*t*t + 2*a[1]*t + a[2];
    }
}

void getGlobalCatmullRomPoint(float gt, std::vector<Point>& pts, float* pos, float* deriv) {
    int   size = (int)pts.size();
    float t    = gt * size;
    int   idx  = (int)t;
    t -= idx;
    int ind[4];
    for (int i = 0; i < 4; i++) ind[i] = (idx + i - 1 + size) % size;
    float p0[3] = {pts[ind[0]].x, pts[ind[0]].y, pts[ind[0]].z};
    float p1[3] = {pts[ind[1]].x, pts[ind[1]].y, pts[ind[1]].z};
    float p2[3] = {pts[ind[2]].x, pts[ind[2]].y, pts[ind[2]].z};
    float p3[3] = {pts[ind[3]].x, pts[ind[3]].y, pts[ind[3]].z};
    getCatmullRomPoint(t, p0, p1, p2, p3, pos, deriv);
}

void renderCatmullRomCurve(std::vector<Point>& pts) {
    glDisable(GL_LIGHTING);
    glBegin(GL_LINE_LOOP);
    glColor3f(1, 1, 1);
    for (int i = 0; i < 100; i++) {
        float pos[3], deriv[3];
        getGlobalCatmullRomPoint(i / 100.0f, pts, pos, deriv);
        glVertex3f(pos[0], pos[1], pos[2]);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Eixos
// ─────────────────────────────────────────────────────────────────────────────
void drawAxes() {
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
        glColor3f(1, 0, 0); glVertex3f(-100, 0, 0); glVertex3f(100, 0, 0);
        glColor3f(0, 1, 0); glVertex3f(0, -100, 0); glVertex3f(0, 100, 0);
        glColor3f(0, 0, 1); glVertex3f(0, 0, -100); glVertex3f(0, 0, 100);
    glEnd();
    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Normais — segmento verde de comprimento 0.5 por vértice
// ─────────────────────────────────────────────────────────────────────────────
void drawGroupNormals(Group& g) {
    glDisable(GL_LIGHTING);
    glColor3f(0, 1, 0.5f);
    float len = 0.5f;
    for (Model& m : g.models) {
        glBegin(GL_LINES);
        for (int i = 0; i < (int)m.vertices.size(); i++) {
            float px = m.vertices[i].x, py = m.vertices[i].y, pz = m.vertices[i].z;
            float nx = m.normals[i].x,  ny = m.normals[i].y,  nz = m.normals[i].z;
            glVertex3f(px, py, pz);
            glVertex3f(px + nx*len, py + ny*len, pz + nz*len);
        }
        glEnd();
    }
    for (Group& sub : g.subGroups) drawGroupNormals(sub);
    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Renderização recursiva dos grupos
// ─────────────────────────────────────────────────────────────────────────────
void drawGroup(Group& g) {
    glPushMatrix();
    float elapsed = sceneTime();
    for (Transform& t : g.transforms) {
        if (t.type == TransformType::CATMULL_ROM) {
            if (showCurves) renderCatmullRomCurve(t.curvePoints);
            float pos[3], deriv[3];
            getGlobalCatmullRomPoint(fmodf(elapsed, t.time) / t.time, t.curvePoints, pos, deriv);
            glTranslatef(pos[0], pos[1], pos[2]);
            if (t.align) {
                float x[3] = {deriv[0], deriv[1], deriv[2]};
                normalize(x);
                float yp[3] = {0, 1, 0}, z[3], y[3], m[16];
                cross(x, yp, z); normalize(z);
                cross(z, x,  y); normalize(y);
                buildRotMatrix(x, y, z, m);
                glMultMatrixf(m);
            }
        } else if (t.type == TransformType::TRANSLATE) {
            glTranslatef(t.x, t.y, t.z);
        } else if (t.type == TransformType::ROTATE) {
            float angle = t.time > 0 ? (fmodf(elapsed, t.time) / t.time) * 360.0f : t.angle;
            glRotatef(angle, t.x, t.y, t.z);
        } else if (t.type == TransformType::SCALE) {
            glScalef(t.x, t.y, t.z);
        }
    }
    for (Model& m : g.models) m.draw();
    if (showNormals) drawGroupNormals(g);
    for (Group& sub : g.subGroups) drawGroup(sub);
    glPopMatrix();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Luzes
// ─────────────────────────────────────────────────────────────────────────────
void setupLights() {
    GLenum ids[] = {GL_LIGHT0, GL_LIGHT1, GL_LIGHT2, GL_LIGHT3,
                    GL_LIGHT4, GL_LIGHT5, GL_LIGHT6, GL_LIGHT7};
    for (int i = 0; i < (int)lights.size() && i < 8; i++) {
        Light&  l  = lights[i];
        GLenum  id = ids[i];
        glEnable(id);
        float white[4] = {1, 1, 1, 1};
        glLightfv(id, GL_DIFFUSE,   white);
        glLightfv(id, GL_SPECULAR,  white);
        glLightfv(id, GL_POSITION,  l.pos);
        if (l.type == LightType::SPOT) {
            glLightfv(id, GL_SPOT_DIRECTION, l.dir);
            glLightf (id, GL_SPOT_CUTOFF,    l.cutoff);
            glLightf (id, GL_SPOT_EXPONENT,  l.exponent);
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Callbacks GLUT
// ─────────────────────────────────────────────────────────────────────────────
void changeSize(int w, int h) {
    if (h == 0) h = 1;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(cam.fov, (float)w / h, cam.near, cam.far);
    glMatrixMode(GL_MODELVIEW);
}

void initCameraFromXML(float x, float y, float z) {
    sphRadius = sqrtf(x*x + y*y + z*z);
    if (sphRadius < 1e-6f) return;
    sphBeta  = asinf(y / sphRadius);
    sphAlpha = atan2f(x, z);
    freeX = x; freeY = y; freeZ = z;
}

void processKeys(unsigned char key, int x, int y) {
    float fx = sinf(lookYaw) * cosf(lookPitch);
    float fy = sinf(lookPitch);
    float fz = cosf(lookYaw) * cosf(lookPitch);
    float rx = cosf(lookYaw), rz = -sinf(lookYaw);

    switch (key) {
        // W/S — zoom (SPHERICAL) ou frente/trás (FREE)
        case 'w': case 'W':
            if (camMode == SPHERICAL) { sphRadius -= sphRadius*0.05f; if (sphRadius < 1) sphRadius = 1; }
            else { freeX += fx*freeMoveSpeed; freeY += fy*freeMoveSpeed; freeZ += fz*freeMoveSpeed; }
            break;
        case 's': case 'S':
            if (camMode == SPHERICAL) sphRadius += sphRadius*0.05f;
            else { freeX -= fx*freeMoveSpeed; freeY -= fy*freeMoveSpeed; freeZ -= fz*freeMoveSpeed; }
            break;
        // A/D — rodar (SPHERICAL) ou strafe (FREE)
        case 'a': case 'A':
            if (camMode == SPHERICAL) sphAlpha -= 0.05f;
            else { freeX += rx*freeMoveSpeed; freeZ += rz*freeMoveSpeed; }
            break;
        case 'd': case 'D':
            if (camMode == SPHERICAL) sphAlpha += 0.05f;
            else { freeX -= rx*freeMoveSpeed; freeZ -= rz*freeMoveSpeed; }
            break;
        // +/- — subir/descer (FREE)
        case '+': freeY += freeMoveSpeed; break;
        case '-': freeY -= freeMoveSpeed; break;
        // Modos de visualização
        case 'f': case 'F': glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);  break;
        case 'l': case 'L': glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);  break;
        case 'p': case 'P': glPolygonMode(GL_FRONT_AND_BACK, GL_POINT); break;
        // Flags
        case 'c': case 'C': showCurves  = !showCurves;  break;
        case 'n': case 'N': showNormals = !showNormals; break;
        case 'x': case 'X': showAxes    = !showAxes;    break;
        case 'v': case 'V':
            if (camMode == SPHERICAL) {
                // Mantém posição, aponta para a origem (0,0,0)
                freeX = camX; freeY = camY; freeZ = camZ;
                // Vetor de camX,camY,camZ → origem, convertido em yaw/pitch
                float dx = 0 - camX, dy = 0 - camY, dz = 0 - camZ;
                float horiz = sqrtf(dx*dx + dz*dz);
                lookYaw   = atan2f(dx, dz);
                lookPitch = atan2f(dy, horiz);
                camMode = FREE;
            } else {
                // FREE → SPHERICAL: converter posição livre para esféricas
                sphRadius = sqrtf(freeX*freeX + freeY*freeY + freeZ*freeZ);
                if (sphRadius < 1.0f) sphRadius = 1.0f;
                sphBeta  = asinf(freeY / (sphRadius + 1e-6f));
                sphAlpha = atan2f(freeX, freeZ);
                camMode = SPHERICAL;
            }
            break;
        // Pausa
        case ' ':
            if (!animPaused) {
                animAccumulated += (glutGet(GLUT_ELAPSED_TIME) - animResumeTime) / 1000.0f;
                animPaused = true;
            } else {
                animResumeTime = glutGet(GLUT_ELAPSED_TIME);
                animPaused = false;
            }
            break;
        case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void processSpecialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT:
            if (camMode == SPHERICAL) sphAlpha -= 0.05f; else lookYaw += 0.05f; break;
        case GLUT_KEY_RIGHT:
            if (camMode == SPHERICAL) sphAlpha += 0.05f; else lookYaw -= 0.05f; break;
        case GLUT_KEY_UP:
            if (camMode == SPHERICAL) { sphBeta += 0.05f; if (sphBeta >  1.5f) sphBeta =  1.5f; }
            else                      { lookPitch += 0.05f; if (lookPitch >  1.5f) lookPitch =  1.5f; }
            break;
        case GLUT_KEY_DOWN:
            if (camMode == SPHERICAL) { sphBeta -= 0.05f; if (sphBeta < -1.5f) sphBeta = -1.5f; }
            else                      { lookPitch -= 0.05f; if (lookPitch < -1.5f) lookPitch = -1.5f; }
            break;
    }
    glutPostRedisplay();
}

void processMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        mouseLeftDown = (state == GLUT_DOWN);
        mouseLastX = x; mouseLastY = y;
    }
    if (button == 3 && state == GLUT_DOWN) {
        if (camMode == SPHERICAL) { sphRadius -= sphRadius*0.05f; if (sphRadius < 1) sphRadius = 1; }
        else { freeX += sinf(lookYaw)*freeMoveSpeed*2; freeZ += cosf(lookYaw)*freeMoveSpeed*2; }
        glutPostRedisplay();
    }
    if (button == 4 && state == GLUT_DOWN) {
        if (camMode == SPHERICAL) sphRadius += sphRadius*0.05f;
        else { freeX -= sinf(lookYaw)*freeMoveSpeed*2; freeZ -= cosf(lookYaw)*freeMoveSpeed*2; }
        glutPostRedisplay();
    }
}

void processMouseMotion(int x, int y) {
    if (!mouseLeftDown) return;
    int dx = x - mouseLastX, dy = y - mouseLastY;
    mouseLastX = x; mouseLastY = y;
    if (camMode == SPHERICAL) {
        sphAlpha -= dx*0.005f;
        sphBeta  -= dy*0.005f;
        if (sphBeta >  1.5f) sphBeta =  1.5f;
        if (sphBeta < -1.5f) sphBeta = -1.5f;
    } else {
        lookYaw   += dx*0.005f;
        lookPitch -= dy*0.005f;
        if (lookPitch >  1.5f) lookPitch =  1.5f;
        if (lookPitch < -1.5f) lookPitch = -1.5f;
    }
    glutPostRedisplay();
}

// ─────────────────────────────────────────────────────────────────────────────
//  renderScene
// ─────────────────────────────────────────────────────────────────────────────
void renderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (camMode == SPHERICAL) {
        camX  = sphRadius * cosf(sphBeta) * sinf(sphAlpha);
        camY  = sphRadius * sinf(sphBeta);
        camZ  = sphRadius * cosf(sphBeta) * cosf(sphAlpha);
        camLX = 0; camLY = 0; camLZ = 0;
    } else {
        camX  = freeX; camY  = freeY; camZ  = freeZ;
        camLX = freeX + sinf(lookYaw) * cosf(lookPitch);
        camLY = freeY + sinf(lookPitch);
        camLZ = freeZ + cosf(lookYaw) * cosf(lookPitch);
    }
    gluLookAt(camX, camY, camZ, camLX, camLY, camLZ, 0, 1, 0);
    setupLights();
    if (showAxes) drawAxes();
    glColor3f(1, 1, 1);
    drawGroup(sceneRoot);

    frame++;
    int t = glutGet(GLUT_ELAPSED_TIME);
    if (t - timebase > 1000) {
        char s[256];
        sprintf(s, "Engine CG | %s | FPS:%.1f | [V]modo [C]curvas [N]normais [X]eixos [SPACE]pausa [ESC]sair",
                camMode == SPHERICAL ? "SPHERICAL" : "FREE",
                frame * 1000.0f / (t - timebase));
        glutSetWindowTitle(s);
        timebase = t; frame = 0;
    }
    glutSwapBuffers();
}

void idle() { glutPostRedisplay(); }

// ─────────────────────────────────────────────────────────────────────────────
//  main
// ─────────────────────────────────────────────────────────────────────────────
int main(int argc, char** argv) {
    if (argc < 2) { printf("Uso: engine <cena.xml>\n"); return 1; }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 800);
    glutCreateWindow("CG@DI-UM");

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { fprintf(stderr, "Erro GLEW\n"); return 1; }

    if (!loadXML(argv[1], win, cam, sceneRoot, lights)) return 1;
    glutReshapeWindow(win.width, win.height);
    initCameraFromXML(cam.px, cam.py, cam.pz);

    glutDisplayFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(processKeys);
    glutSpecialFunc(processSpecialKeys);
    glutMouseFunc(processMouse);
    glutMotionFunc(processMouseMotion);
    glutIdleFunc(idle);

    animResumeTime = glutGet(GLUT_ELAPSED_TIME);

    glEnable(GL_DEPTH_TEST);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glClearColor(0, 0, 0, 0);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_RESCALE_NORMAL);
    float amb[4] = {1, 1, 1, 1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glutMainLoop();
    return 0;
}