#include <GL/glut.h>
#include <stdlib.h>
#include <iostream>

static int base = 0, shoulder = 0, elbow = 0, wrist_1 = 0, wrist_2 = 0, gripper = 45;

void init(void) {
  glClearColor(0.0, 0.0, 0.0, 0.0);
  glShadeModel(GL_FLAT);
}

void display(void) {
  glClear(GL_COLOR_BUFFER_BIT);
  glPushMatrix();

  // BASE
  glRotatef((GLfloat)base, 0.0, 1.0, 0.0);

  glPushMatrix();
  glScalef(1.0, 0.2, 1.0);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(1.0, 0.2, 1.0);
  glColor3f(1.0, 0.0, 0.0);
  glutSolidCube(0.99);
  glPopMatrix();

  // SHOULDER
  glTranslatef(0.0, 0.2, 0.0);
  glRotatef((GLfloat)shoulder, 0.0, 0.0, 1.0);
  glTranslatef(1.0, 0.0, 0.0);

  glPushMatrix();
  glScalef(2.0, 0.4, 1.0);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(2.0, 0.4, 1.0);
  glColor3f(0.0, 1.0, 0.0);
  glutSolidCube(0.99);
  glPopMatrix();


  // ELBOW
  glTranslatef(1.0, 0.0, 0.0);
  glRotatef((GLfloat)elbow, 0.0, 0.0, 1.0);
  glTranslatef(1.0, 0.0, 0.0);

  glPushMatrix();
  glScalef(2.0, 0.4, 1.0);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(2.0, 0.4, 1.0);
  glColor3f(0.0, 0.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();


  // WRIST_1
  glTranslatef(1.3, 0.0, 0.0);
  glRotatef((GLfloat)wrist_1, 1.0, 0.0, 0.0);

  glPushMatrix();
  glScalef(0.6, 0.2, 0.8);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(0.6, 0.2, 0.8);
  glColor3f(1.0, 1.0, 0.0);
  glutSolidCube(0.99);
  glPopMatrix();

  // WRIST_2
  glRotatef((GLfloat)wrist_2, 0.0, 0.0, 1.0);
  glTranslatef(0.6, 0.0, 0.0);

  glPushMatrix();
  glScalef(0.6, 0.2, 0.8);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(0.6, 0.2, 0.8);
  glColor3f(1.0, 0.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  glPushMatrix();

  // INIT_GRIPPER_UP
  glRotatef((GLfloat)gripper, 0.0, 0.0, 1.0);
  glTranslatef(0.45, 0.0, 0.0);

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(0.0, 1.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  // END_GRIPPER_UP
  glRotatef((GLfloat)-75, 0.0, 0.0, 1.0);
  glTranslatef(0.2, 0.2, 0.0);

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(0.0, 1.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  glPopMatrix();

  // INIT_GRIPPER_DOWN
  glPushMatrix();

  glRotatef((GLfloat)-gripper, 0.0, 0.0, 1.0);
  glTranslatef(0.45, 0.0, 0.0);

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(0.0, 1.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  // END_GRIPPER_DOWN
  glPushMatrix();

  glRotatef((GLfloat)75, 0.0, 0.0, 1.0);
  glTranslatef(0.2, -0.2, 0.0);

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(1.0, 1.0, 1.0);
  glutWireCube(1.0);
  glPopMatrix();

  glPushMatrix();
  glScalef(0.35, 0.05, 0.8);
  glColor3f(0.0, 1.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  glPopMatrix();
  glPopMatrix();
  glPopMatrix();
  glutSwapBuffers();
}

void reshape(int w, int h) {
  glViewport(0, 0, (GLsizei)w, (GLsizei)h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(65.0, (GLfloat)w / (GLfloat)h, 1.0, 20.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glTranslatef(0.0, 0.0, -10.0);
}

void keyboard(unsigned char key, int x, int y) {
  switch (key) {
    case 'b':
      base = (base + 5) % 360;
      break;
    case 'B':
      base = (base - 5) % 360;
      break;
    case 's':
      shoulder = std::min(shoulder + 5, 180);
      break;
    case 'S':
      shoulder = std::max(shoulder - 5, 0);
      break;
    case 'e':
      elbow = std::min(elbow + 5, 45);
      break;
    case 'E':
      elbow = std::max(elbow - 5, -45);
      break;
    case 'w':
      wrist_1 = (wrist_1 + 5) % 360;
      break;
    case 'W':
      wrist_1 = (wrist_1 - 5) % 360;
      break;
    case 'q':
      wrist_2 = std::min(wrist_2 + 5, 30);
      break;
    case 'Q':
      wrist_2 = std::max(wrist_2 - 5, -30);
      break;
    case 'p':
      gripper = std::min(gripper + 5, 55);
      break;
    case 'P':
      gripper = std::max(gripper - 5, 25);
      break;
    case 27:
      exit(0);
      break;
  }
  glutPostRedisplay();
}

int main(int argc, char** argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow(argv[0]);
  init();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);
  glutMainLoop();
  return 0;
}
