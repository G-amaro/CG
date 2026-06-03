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

AppWindow win;
Camera cam;
//std::vector<Model> models;
Group sceneRoot;

bool showAxes = true;

// Variáveis da Câmara Interativa
float camRadius = 0.0f; 
float camAlpha = 0.0f;    
float camBeta = 0.0f;
float camX, camY, camZ;


int timebase = 0, frame = 0;


void drawAxes() {
  glBegin(GL_LINES);

  glColor3f(1.0f, 0.0f, 0.0f);
  glVertex3f(-100.0f, 0.0f, 0.0f);
  glVertex3f(100.0f, 0.0f, 0.0f);

  glColor3f(0.0f, 1.0f, 0.0f);
  glVertex3f(0.0f, -100.0f, 0.0f);
  glVertex3f(0.0f, 100.0f, 0.0f);

  glColor3f(0.0f, 0.0f, 1.0f);
  glVertex3f(0.0f, 0.0f, -100.0f);
  glVertex3f(0.0f, 0.0f, 100.0f);

  glEnd();
}

void getCatmullRomPoint(float t, float *p0, float *p1, float *p2, float *p3, float *pos, float *deriv) {
    float m[4][4] = { {-0.5f,  1.5f, -1.5f,  0.5f},
                      { 1.0f, -2.5f,  2.0f, -0.5f},
                      {-0.5f,  0.0f,  0.5f,  0.0f},
                      { 0.0f,  1.0f,  0.0f,  0.0f} };

    for (int i = 0; i < 3; i++) {
        float p[4] = { p0[i], p1[i], p2[i], p3[i] };
        float a[4];

        for (int j = 0; j < 4; j++) {
            a[j]= m[j][0]*p[0] + m[j][1]*p[1] + m[j][2]*p[2] + m[j][3]*p[3];
        }

        pos[i] = a[0] * pow(t,3) + a[1] * pow(t,2) + a[2] * t + a[3];

        deriv[i] = 3*a[0]*pow(t,2) + 2* a[1] * t + a[2];
    }
}

void getGlobalCatmullRomPoint(float gt, std::vector<Point> &p, float *pos, float *deriv) {
    int size = p.size();
    float t = gt * size;
    int index = floor(t);

    t = t -index;

    int indices[4];
    for (int i = 0; i < 4; i++) {
        indices[i] = (index + i -1 +size) % size;
    }

    float p0[3] = {p[indices[0]].x, p[indices[0]].y, p[indices[0]].z};
    float p1[3] = {p[indices[1]].x, p[indices[1]].y, p[indices[1]].z};
    float p2[3] = {p[indices[2]].x, p[indices[2]].y, p[indices[2]].z};
    float p3[3] = {p[indices[3]].x, p[indices[3]].y, p[indices[3]].z};

    getCatmullRomPoint(t, p0, p1, p2, p3, pos, deriv);
}

void buildRotMatrix(float *x, float *y, float *z, float *m) {
    m[0]  = x[0]; m[1]  = x[1]; m[2]  = x[2];  m[3]  = 0;
    m[4]  = y[0]; m[5]  = y[1]; m[6]  = y[2];  m[7]  = 0;
    m[8]  = z[0]; m[9]  = z[1]; m[10] = z[2];  m[11] = 0;
    m[12] = 0   ; m[13] = 0;    m[14] = 0;     m[15] = 1;
}

void cross(float *a, float *b, float *res) {
    res[0] = a[1] * b[2] - a[2] * b[1];
    res[1] = a[2] * b[0] - a[0] * b[2];
    res[2] = a[0] * b[1] - a[1] * b[0];
}

void normalize(float *a) {
    float l = sqrt(a[0]*a[0] + a[1]*a[1] + a[2]*a[2]);
    if (l == 0) return;
    a[0] /= l; a[1] /= l; a[2] /= l;
}

void renderCatmullRomCurve(std::vector<Point> &p) {
    glBegin(GL_LINE_LOOP);
    glColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 100; i++) {
        float pos[3], deriv[3];
        getGlobalCatmullRomPoint(i / 100.0f, p, pos, deriv);
        glVertex3f(pos[0], pos[1], pos[2]);
    }
    glEnd();
}

void drawGroup(Group &g) {
    glPushMatrix();
    float elapsedSec = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;

    for (Transform &t : g.transforms) {
        if (t.type == TransformType::CATMULL_ROM) {
            renderCatmullRomCurve(t.curvePoints);

            float pos[3], deriv[3];
            float gt = fmod(elapsedSec, t.time)/t.time;
            getGlobalCatmullRomPoint(gt, t.curvePoints, pos, deriv);
            glTranslatef(pos[0], pos[1], pos[2]);

            if (t.align) {
                float x[3] = {deriv[0], deriv[1], deriv[2]};
                normalize(x);
                float y_prev[3] = {0,1,0}, z[3], y[3], m[16];
                cross(x, y_prev, z); normalize(z);
                cross(z, x, y); normalize(y);
                buildRotMatrix(x, y, z, m);
                glMultMatrixf(m);

            }
        }
        else if (t.type == TransformType::TRANSLATE) {
            glTranslatef(t.x, t.y, t.z);
        } else if (t.type == TransformType::ROTATE) {
            if (t.time > 0) { // Rotação animada (Fase 3)
                float angle = (fmod(elapsedSec, t.time) / t.time) * 360.0f;
                glRotatef(angle, t.x, t.y, t.z);
            } else { // Rotação estática (Fase 2)
                glRotatef(t.angle, t.x, t.y, t.z);
            }
        } else if (t.type == TransformType::SCALE) {
            glScalef(t.x, t.y, t.z);
        }
    }

    for (Model &m : g.models) {
        m.draw();
    }

    for (Group &sub : g.subGroups) {
        drawGroup(sub);
    }

    glPopMatrix();
}

void changeSize(int w, int h) {
  if (h == 0)
    h = 1;
  float ratio = w * 1.0f / h;

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glViewport(0, 0, w, h);

  gluPerspective(cam.fov, ratio, cam.near, cam.far);
  glMatrixMode(GL_MODELVIEW);
}

void initCameraFromXML(float xmlX, float xmlY, float xmlZ) {
    camRadius = sqrt(xmlX*xmlX + xmlY*xmlY + xmlZ*xmlZ);
    if (camRadius == 0.0f) return;
    camBeta = asin(xmlY / camRadius);
    camAlpha = atan2(xmlX, xmlZ);
}

void processKeys(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': case 'W': 
            camRadius -= 5.0f; 
            if (camRadius < 5.0f) 
              camRadius = 5.0f; 
            break;
        case 's': case 'S': 
            camRadius += 5.0f; 
            break;
                case '1': 
            glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
            break;
        case '2': 
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            break;
        case '3': 
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            break;
        case 'p': case 'P': 
            showAxes = !showAxes;
            break;
    }
    glutPostRedisplay();
}

void processSpecialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_RIGHT: 
          camAlpha -= 0.1f; 
          break;
        case GLUT_KEY_LEFT:  
          camAlpha += 0.1f; 
          break;
        case GLUT_KEY_UP:    
            camBeta += 0.1f; 
            if (camBeta > 1.5f) 
              camBeta = 1.5f;
            break;
        case GLUT_KEY_DOWN:  
            camBeta -= 0.1f; 
            if (camBeta < -1.5f) 
              camBeta = -1.5f;
            break;
    }
    glutPostRedisplay();
}

void renderScene(void) {
    //limpar buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    camX = camRadius * cos(camBeta) * sin(camAlpha);
    camY = camRadius * sin(camBeta);
    camZ = camRadius * cos(camBeta) * cos(camAlpha);

    //posicionar camera
    gluLookAt(camX, camY, camZ,
                  0.0, 0.0, 0.0,
                  0.0, 1.0, 0.0);


    if (showAxes) {
        drawAxes();
    }

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glColor3f(1.0f, 1.0f, 1.0f);

    // for (Model &m : models) {
    //   m.draw();
    // }

    //Desenhar a cena
    drawGroup(sceneRoot);

    //calculo de fps
    frame++;
    int time = glutGet(GLUT_ELAPSED_TIME);
    if (time - timebase > 1000) {
        float fps = frame * 1000.0 / (time - timebase);
        timebase = time;
        frame = 0;
        char s[50];
        sprintf(s, "Engine FPS: %.2f", fps);
        glutSetWindowTitle(s);
    }

    glutSwapBuffers();
}

void idle() {
    glutPostRedisplay();
}



int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: engine <xml_file>\n");
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 800);
    glutCreateWindow("CG@DI-UM");

    glewExperimental = GL_TRUE; 
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        fprintf(stderr, "Error GLEW: %s\n", glewGetErrorString(err));
        return 1;
    }

    if (!loadXML(argv[1], win, cam, sceneRoot))
        return 1;

    glutReshapeWindow(win.width, win.height);

    initCameraFromXML(cam.px, cam.py, cam.pz);

    glutDisplayFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(processKeys);
    glutSpecialFunc(processSpecialKeys);
    glutIdleFunc(idle);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glutMainLoop();

    return 0;
}

