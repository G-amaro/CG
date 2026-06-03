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

void drawGroup(Group &g) {
    glPushMatrix();

    for (Transform &t : g.transforms) {
        if (t.type == TransformType::TRANSLATE) {
            glTranslatef(t.x, t.y, t.z);
        } else if (t.type == TransformType::ROTATE) {
            glRotatef(t.angle, t.x, t.y, t.z);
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
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  camX = camRadius * cos(camBeta) * sin(camAlpha);
  camY = camRadius * sin(camBeta);
  camZ = camRadius * cos(camBeta) * cos(camAlpha);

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
  
  drawGroup(sceneRoot);

  glutSwapBuffers();
}

int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

  // if (!loadXML(argv[1], win, cam, models))
  //   return 1;

  if (!loadXML(argv[1], win, cam, sceneRoot))
    return 1;

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowSize(win.width, win.height);
  glutCreateWindow("CG@DI-UM");

  initCameraFromXML(cam.px, cam.py, cam.pz);

  glutDisplayFunc(renderScene);
  glutReshapeFunc(changeSize);
  glutKeyboardFunc(processKeys);
  glutSpecialFunc(processSpecialKeys);

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  glutMainLoop();

  return 1;
}