#include <GL/glut.h>
#include <stdlib.h>
#include <iostream>
#include <cmath>

#define DIST_THRESHOLD 1.3

static int base = 0, shoulder = 0, elbow = 0, wrist_1 = 0, wrist_2 = 0, gripper = 45;

// variavel para salvar a posicao da garra
double gripper_x = 0.0, gripper_y = 0.0, gripper_z = 0.0; 

// distancia entre o obj e a garra
double dist_grip_obj;

// posição do objeto e da caixa no mundo
double obj_x = 4.0, obj_y = 0.0, obj_z = 0.0; 
double box_x = -4.0, box_y = 0.0, box_z = 0.0; 

bool object_attached = false;

void getGripperPosition(double& x, double& y, double& z){
  // converte os angulos para rad
  double base_rad = base * M_PI / 180.0;
  double shoulder_rad = shoulder * M_PI / 180.0;
  double elbow_rad = elbow * M_PI / 180.0;
  double wrist_2_rad = wrist_2 * M_PI / 180.0;

  // Comprimentos dos segmentos do braço
  const double L1 = 2.0; // Shoulder
  const double L2 = 2.0; // Elbow
  const double L3 = 1.3 + 0.6; // Wrists
  const double L4 = 0.7; // Offset da Garra
    
  double local_x = 0;
  double local_y = 0;

  double current_angle = shoulder_rad;
  local_x += L1 * cos(current_angle);
  local_y += L1 * sin(current_angle);

  current_angle += elbow_rad;
  local_x += L2 * cos(current_angle);
  local_y += L2 * sin(current_angle);
    
  current_angle += wrist_2_rad;
  local_x += L3 * cos(current_angle);
  local_y += L3 * sin(current_angle);
    
  local_x += L4 * cos(current_angle);
  local_y += L4 * sin(current_angle);

    // Aplica a rotação da base para obter as coordenadas do mundo
    x = local_x * cos(base_rad);
    z = -local_x * sin(base_rad);
    y = local_y + 0.2; // Adiciona a altura da base

}


void init(void) {
  glClearColor(0.0, 0.0, 0.0, 0.0);
  glShadeModel(GL_FLAT);
  glEnable(GL_DEPTH_TEST);
}


void objAttached(void) {
  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glPushMatrix();

  // Caixa
  glPushMatrix();
  glTranslatef((GLfloat)box_x, (GLfloat)box_y, (GLfloat)box_z);
  glColor3f(1.0, 0.0, 1.0);
  
  glPushMatrix();
  glTranslatef(0.0, -0.15, 0.0);
  glScalef(1.0, 0.1, 1.0);
  glutSolidCube(1.0);
  glPopMatrix();
  
  glPushMatrix(); glTranslatef(-0.35, 0.0, 0.0); glScalef(0.2, 0.5, 1.0); glutSolidCube(0.5); glPopMatrix();
  glPushMatrix(); glTranslatef( 0.35, 0.0, 0.0); glScalef(0.2, 0.5, 1.0); glutSolidCube(0.5); glPopMatrix();
  glPushMatrix(); glTranslatef(0.0, 0.0, -0.35); glScalef(1.0, 0.5, 0.2); glutSolidCube(0.5); glPopMatrix();
  glPushMatrix(); glTranslatef(0.0, 0.0,  0.35); glScalef(1.0, 0.5, 0.2); glutSolidCube(0.5); glPopMatrix();
  glPopMatrix();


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

  // Objeto
  glPushMatrix();
  glTranslatef((GLfloat)gripper_x-obj_x, (GLfloat)gripper_y-obj_y, (GLfloat)gripper_z-obj_z);
  glScalef(0.35, 0.35, 0.35);
  glColor3f(1.0, 1.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  glPopMatrix();

  glPopMatrix();
  glutSwapBuffers();
}

void objDeattached(void) {
  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glPushMatrix();

  // Objeto
  glPushMatrix();
  glTranslatef((GLfloat)obj_x, (GLfloat)obj_y, (GLfloat)obj_z);
  /* glTranslatef(0.0, 0.0, 0.0); */
  glScalef(0.35, 0.35, 0.35);
  glColor3f(1.0, 1.0, 1.0);
  glutSolidCube(0.99);
  glPopMatrix();

  // Caixa
  glPushMatrix();
  glTranslatef((GLfloat)box_x, (GLfloat)box_y, (GLfloat)box_z);
  glColor3f(1.0, 0.0, 1.0);
  
  glPushMatrix();
  glTranslatef(0.0, -0.15, 0.0);
  glScalef(1.0, 0.1, 1.0);
  glutSolidCube(1.0);
  glPopMatrix();
  
  glPushMatrix(); glTranslatef(-0.35, 0.0, 0.0); glScalef(0.2, 0.5, 1.0); glutSolidCube(0.5); glPopMatrix();
  glPushMatrix(); glTranslatef( 0.35, 0.0, 0.0); glScalef(0.2, 0.5, 1.0); glutSolidCube(0.5); glPopMatrix();
  glPushMatrix(); glTranslatef(0.0, 0.0, -0.35); glScalef(1.0, 0.5, 0.2); glutSolidCube(0.5); glPopMatrix();
  glPushMatrix(); glTranslatef(0.0, 0.0,  0.35); glScalef(1.0, 0.5, 0.2); glutSolidCube(0.5); glPopMatrix();
  glPopMatrix();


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

  glPopMatrix();
  glutSwapBuffers();
}

void display(void) {
  if (object_attached) {
    objAttached();
  } else {
    objDeattached();
  }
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
      base = (base + 2) % 360;
      break;
    case 'B':
      base = (base - 2) % 360;
      break;
    case 's':
      // shoulder = std::min(shoulder + 5, 180);
      shoulder = (shoulder + 2) % 360;
      break;
    case 'S':
      // shoulder = std::max(shoulder - 5, 0);
      shoulder = (shoulder - 2) % 360;
      break;
    case 'e':
      // elbow = std::min(elbow + 5, 45);
      elbow = (elbow + 2) % 360;
      break;
    case 'E':
      // elbow = std::max(elbow - 5, -45);
      elbow = (elbow - 2) % 360;
      break;
    case 'w':
      wrist_1 = (wrist_1 + 2) % 360;
      break;
    case 'W':
      wrist_1 = (wrist_1 - 2) % 360;
      break;
    case 'q':
      // wrist_2 = std::min(wrist_2 + 5, 30);
      wrist_2 = (wrist_2 + 2) % 360;
      break;
    case 'Q':
      // wrist_2 = std::max(wrist_2 - 5, -30);
      wrist_2 = (wrist_2 - 2) % 360;
      break;
    case 'p':
      // gripper = std::min(gripper + 5, 55);
      gripper = (gripper + 2) % 360;
      break;
    case 'P':
      // gripper = std::max(gripper - 5, 25);
      gripper = (gripper - 2) % 360;
      break;
    case 'o':
      if(!object_attached){
        getGripperPosition(gripper_x, gripper_y, gripper_z);
        std::cout << "----------" << std::endl; 
        std::cout << "gripper x: " << gripper_x << std::endl;
        std::cout << "gripper y: " << gripper_y << std::endl;
        std::cout << "gripper z: " << gripper_z << std::endl;
        std::cout << "----------" << std::endl; 
        std::cout << "obj x: " << obj_x << std::endl;
        std::cout << "obj y: " << obj_y << std::endl;
        std::cout << "obj z: " << obj_z << std::endl;
        dist_grip_obj = sqrt(pow(gripper_x - obj_x, 2) + pow(gripper_y - obj_y, 2) + pow(gripper_z - obj_z, 2));
        std::cout << "----------" << std::endl; 
        std::cout << "dist: " << dist_grip_obj << std::endl;
        if(dist_grip_obj < DIST_THRESHOLD) {
          std::cout << "acoplou" << std::endl;
          object_attached = !object_attached;
        }
      }
      else {
        getGripperPosition(gripper_x, gripper_y, gripper_z);
        std::cout << "soltou" << std::endl;
        obj_x = gripper_x;
        obj_y = gripper_y;
        obj_z = gripper_z;
        object_attached = !object_attached;
      }
      break;
    case 27:
      exit(0);
      break;
  }
  glutPostRedisplay();
}

int main(int argc, char** argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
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
