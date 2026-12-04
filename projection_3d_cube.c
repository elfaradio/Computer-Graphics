
#include <bits/stdc++.h>
#include <GL/glut.h>
using namespace std;

int projection = 1;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0, 0, -6);

    glColor3f(0, 0, 1);

    glutWireCube(2);

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == 'o' || key == 'O')
        projection = 0;

    if (key == 'p' || key == 'P')
        projection = 1;

    glutPostRedisplay();
}

void init()
{
    glClearColor(1, 1, 1, 1);

    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (projection == 0)
        glOrtho(-3, 3, -3, 3, 1, 100);
    else
        gluPerspective(45, 1, 1, 100);

    glMatrixMode(GL_MODELVIEW);
}

void reshape(int w, int h)
{
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (projection == 0)
        // glOrtho(L, R, B, T, N, F);
        glOrtho(-3, 3, -3, 3, 1, 100);
    else
        gluPerspective(45, (float)w / h, 1, 100);
    // gluPerspective(FOV, Aspect, Near, Far);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(700, 700);

    glutCreateWindow("3D Cube Projection");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
