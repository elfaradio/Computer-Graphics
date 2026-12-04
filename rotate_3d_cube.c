
#include <bits/stdc++.h>
#include <GL/glut.h>
using namespace std;

float angleX = 0;
float angleY = 0;
float angleZ = 0;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Move cube away from camera
    glTranslatef(0, 0, -6);

    // Rotate cube
    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);
    glRotatef(angleZ, 0, 0, 1);

    // Cube color
    glColor3f(0, 0, 1);

    // Draw cube
    glutWireCube(2);

    glutSwapBuffers();
}

void update(int value)
{
    angleX += 1;
    angleY += 1;
    angleZ += 1;

    if (angleX >= 360)
        angleX = 0;
    if (angleY >= 360)
        angleY = 0;
    if (angleZ >= 360)
        angleZ = 0;

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

void init()
{
    glClearColor(1, 1, 1, 1);

    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45, 1, 1, 100);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(700, 700);

    glutCreateWindow("3D Cube Rotation");

    init();

    glutDisplayFunc(display);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
