#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include "model.h"
#include "parser.h"
#include <vector>

AppWindow win;
Camera cam;
std::vector<Model> models;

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

void renderScene(void) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  gluLookAt(cam.px, cam.py, cam.pz, cam.lx, cam.ly, cam.lz, cam.ux, cam.uy,
            cam.uz);

  drawAxes();

  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glColor3f(1.0f, 1.0f, 1.0f);

  for (Model &m : models) {
    m.draw();
  }

  glutSwapBuffers();
}

int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

  if (!loadXML(argv[1], win, cam, models))
    return 1;

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowSize(win.width, win.height);
  glutCreateWindow("CG@DI-UM");

  glutDisplayFunc(renderScene);
  glutReshapeFunc(changeSize);

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

  glutMainLoop();

  return 1;
}