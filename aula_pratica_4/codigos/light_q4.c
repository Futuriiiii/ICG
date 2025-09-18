/*
 * Copyright (c) 1993-1997, Silicon Graphics, Inc.
 * ALL RIGHTS RESERVED 
 * Permission to use, copy, modify, and distribute this software for 
 * any purpose and without fee is hereby granted, provided that the above
 * copyright notice appear in all copies and that both the copyright notice
 * and this permission notice appear in supporting documentation, and that 
 * the name of Silicon Graphics, Inc. not be used in advertising
 * or publicity pertaining to distribution of the software without specific,
 * written prior permission. 
 *
 * THE MATERIAL EMBODIED ON THIS SOFTWARE IS PROVIDED TO YOU "AS-IS"
 * AND WITHOUT WARRANTY OF ANY KIND, EXPRESS, IMPLIED OR OTHERWISE,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTY OF MERCHANTABILITY OR
 * FITNESS FOR A PARTICULAR PURPOSE.  IN NO EVENT SHALL SILICON
 * GRAPHICS, INC.  BE LIABLE TO YOU OR ANYONE ELSE FOR ANY DIRECT,
 * SPECIAL, INCIDENTAL, INDIRECT OR CONSEQUENTIAL DAMAGES OF ANY
 * KIND, OR ANY DAMAGES WHATSOEVER, INCLUDING WITHOUT LIMITATION,
 * LOSS OF PROFIT, LOSS OF USE, SAVINGS OR REVENUE, OR THE CLAIMS OF
 * THIRD PARTIES, WHETHER OR NOT SILICON GRAPHICS, INC.  HAS BEEN
 * ADVISED OF THE POSSIBILITY OF SUCH LOSS, HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, ARISING OUT OF OR IN CONNECTION WITH THE
 * POSSESSION, USE OR PERFORMANCE OF THIS SOFTWARE.
 * 
 * US Government Users Restricted Rights 
 * Use, duplication, or disclosure by the Government is subject to
 * restrictions set forth in FAR 52.227.19(c)(2) or subparagraph
 * (c)(1)(ii) of the Rights in Technical Data and Computer Software
 * clause at DFARS 252.227-7013 and/or in similar or successor
 * clauses in the FAR or the DOD or NASA FAR Supplement.
 * Unpublished-- rights reserved under the copyright laws of the
 * United States.  Contractor/manufacturer is Silicon Graphics,
 * Inc., 2011 N.  Shoreline Blvd., Mountain View, CA 94039-7311.
 *
 * OpenGL(R) is a registered trademark of Silicon Graphics, Inc.
 */

/*
 *  light.c
 *  This program demonstrates the use of the OpenGL lighting
 *  model.  A sphere is drawn using a grey material characteristic.
 *  A single light source illuminates the object.
 */
#include <GL/glut.h>
#include <stdlib.h>
#include <iostream>

bool red = true, green = true, blue = true;
int spin = 0;

/*  Initialize material property, light source, lighting model,
 *  and depth buffer.
 */
void init(void) 
{
   
   GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
   GLfloat mat_shininess[] = { 50.0 };
   // luz 0 - vermelha
   GLfloat light0_position[] = { 0.0, 1.0, 1.0, 1.0 };    // w = 1 -> luz posicional/pontual em (x,y,z)
   GLfloat light0_ambient [] = { 0.5, 0.0, 0.0, 1.0 };    // contribuição residual daquela fonte de luz na cena
   GLfloat light0_diffuse [] = { 1.0, 0.0, 0.0, 1.0 };    // cor da  luz
   GLfloat light0_specular [] = { 1.0, 0.0, 0.0, 1.0 };   // cor da reflexão daquela fonte de luz
   GLfloat spot0_direction [] = { 0.0 , -0.75 , -1.0 };     // direção para onde a luz aponta
   // luz 1 - verde
   GLfloat light1_position [] = { 1.0 , -0.5 , 1.0 , 1.0 }; // w = 1 -> luz posicional/pontual em (x,y,z)
   GLfloat light1_ambient [] = { 0.0 , 0.5 , 0.0 , 1.0 };   // contribuição residual daquela fonte de luz na cena
   GLfloat light1_diffuse [] = { 0.0 , 1.0 , 0.0 , 1.0 };   // cor da  luz
   GLfloat light1_specular [] = { 0.0 , 1.0 , 0.0 , 1.0 };  // cor da reflexão daquela fonte de luz
   GLfloat spot1_direction [] = { -1.0 , 0.25 , -1.0 };       // direção para onde a luz aponta
   // luz 2 - azul
   GLfloat light2_position [] = { -1.0 , -0.5 , 1.0 , 1.0 }; // w = 1 -> luz posicional/pontual em (x,y,z)
   GLfloat light2_ambient [] = { 0.0 , 0.0 , 0.5 , 1.0 };   // contribuição residual daquela fonte de luz na cena
   GLfloat light2_diffuse [] = { 0.0 , 0.0 , 1.0 , 1.0 };   // cor da  luz
   GLfloat light2_specular [] = { 0.0 , 0.0 , 1.0 , 1.0 };  // cor da reflexão daquela fonte de luz
   GLfloat spot2_direction [] = { 1.0 , 0.25 , -1.0 };       // direção para onde a luz aponta

   glClearColor (0.0, 0.0, 0.0, 0.0);
   glShadeModel (GL_SMOOTH);

   glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
   glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

   glEnable(GL_LIGHTING);
   glEnable(GL_DEPTH_TEST);

   // configura luz 0 - vermelha
   glPushMatrix();
   glRotatef((GLfloat) spin, 1.0, 0.0, 0.0);
   glLightfv (GL_LIGHT0, GL_POSITION, light0_position);
   glLightfv (GL_LIGHT0, GL_AMBIENT, light0_ambient );
   glLightfv (GL_LIGHT0, GL_DIFFUSE, light0_diffuse );
   glLightfv (GL_LIGHT0, GL_SPECULAR, light0_specular );
   glPopMatrix();
   glLightf (GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.2);
   glLightf (GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.8);
   glLightf (GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.2);
   glLightf (GL_LIGHT0, GL_SPOT_CUTOFF, 180.0);
   glLightfv (GL_LIGHT0, GL_SPOT_DIRECTION, spot0_direction );
   glLightf (GL_LIGHT0, GL_SPOT_EXPONENT, 2.0);
   
   // configura luz 1 - verde
   glPushMatrix();
   glRotatef((GLfloat) spin, 0.0, 1.0, 0.0);
   glLightfv (GL_LIGHT1, GL_POSITION, light1_position);
   glLightfv (GL_LIGHT1, GL_AMBIENT, light1_ambient );
   glLightfv (GL_LIGHT1, GL_DIFFUSE, light1_diffuse );
   glLightfv (GL_LIGHT1, GL_SPECULAR, light1_specular );
   glPopMatrix();
   glLightf (GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.2);
   glLightf (GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.8);
   glLightf (GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.2);
   glLightf (GL_LIGHT1, GL_SPOT_CUTOFF, 180.0);
   glLightfv (GL_LIGHT1, GL_SPOT_DIRECTION, spot1_direction );
   glLightf (GL_LIGHT1, GL_SPOT_EXPONENT, 2.0);

   // configura luz 2 - azul
   glPushMatrix();
   glRotatef((GLfloat) spin, 0.0, 0.0, 1.0);
   glLightfv (GL_LIGHT2, GL_POSITION, light2_position);
   glLightfv (GL_LIGHT2, GL_AMBIENT, light2_ambient );
   glLightfv (GL_LIGHT2, GL_DIFFUSE, light2_diffuse );
   glLightfv (GL_LIGHT2, GL_SPECULAR, light2_specular );
   glPopMatrix();
   glLightf (GL_LIGHT2, GL_CONSTANT_ATTENUATION, 0.2);
   glLightf (GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.8);
   glLightf (GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.2);
   glLightf (GL_LIGHT2, GL_SPOT_CUTOFF, 180.0);
   glLightfv (GL_LIGHT2, GL_SPOT_DIRECTION, spot2_direction );
   glLightf (GL_LIGHT2, GL_SPOT_EXPONENT, 2.0);

   if (red) 
      glEnable(GL_LIGHT0);
   else if (!red) 
      glDisable(GL_LIGHT0);

   if (green)
      glEnable(GL_LIGHT1);
   else if (!green)
      glDisable(GL_LIGHT1);

   if (blue)
      glEnable(GL_LIGHT2);
   else if (!blue)
      glDisable(GL_LIGHT2);

   glutPostRedisplay();
}

void display(void)
{
   glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
   glutSolidSphere (1.0, 20, 16);
   glFlush ();
}

void reshape (int w, int h)
{
   glViewport (0, 0, (GLsizei) w, (GLsizei) h);
   glMatrixMode (GL_PROJECTION);
   glLoadIdentity();
   if (w <= h)
      glOrtho (-1.5, 1.5, -1.5*(GLfloat)h/(GLfloat)w,
         1.5*(GLfloat)h/(GLfloat)w, -10.0, 10.0);
   else
      glOrtho (-1.5*(GLfloat)w/(GLfloat)h,
         1.5*(GLfloat)w/(GLfloat)h, -1.5, 1.5, -10.0, 10.0);
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y)
{
   switch (key) {
     case 'r':
      red = !red;
      init();
      break;
     case 'g':
      green = !green;
      init();
      break;
     case 'b':
      blue = !blue;
      init();
      break;
      case 27:
         exit(0);
         break;
   }
}

void mouse(int button, int state, int x, int y)
{
   switch (button) {
      case GLUT_LEFT_BUTTON:
         if (state == GLUT_DOWN) {
            spin = (spin + 5) % 360;
            init();
         }
         break;
       case GLUT_RIGHT_BUTTON:
         if (state == GLUT_DOWN) {
           spin = (spin - 5) % 360;
           init();
         }
         break;
      default:
         break;
   }
}

int main(int argc, char** argv)
{
   glutInit(&argc, argv);
   glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
   glutInitWindowSize (500, 500); 
   glutInitWindowPosition (100, 100);
   glutCreateWindow (argv[0]);
   init ();
   glutDisplayFunc(display); 
   glutReshapeFunc(reshape);
   glutKeyboardFunc(keyboard);
   glutMouseFunc(mouse);
   glutMainLoop();
   return 0;
}
