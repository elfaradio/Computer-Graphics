#include <GL/glut.h>
using namespace std;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // House body
    glColor3f(1, 0.8, 0);

    glBegin(GL_QUADS);
    glVertex2f(100, 100);
    glVertex2f(400, 100);
    glVertex2f(400, 300);
    glVertex2f(100, 300);
    glEnd();

    // Roof
    glColor3f(1, 0, 0);

    glBegin(GL_TRIANGLES);
    glVertex2f(80, 300);
    glVertex2f(420, 300);
    glVertex2f(250, 400);
    glEnd();

    // Door
    glColor3f(0.5, 0.2, 0);

    glBegin(GL_QUADS);
    glVertex2f(220, 100);
    glVertex2f(280, 100);
    glVertex2f(280, 200);
    glVertex2f(220, 200);
    glEnd();

    // Left window
    glColor3f(0, 0.7, 1);

    glBegin(GL_QUADS);
    glVertex2f(130, 200);
    glVertex2f(190, 200);
    glVertex2f(190, 260);
    glVertex2f(130, 260);
    glEnd();

    // Right window
    glBegin(GL_QUADS);
    glVertex2f(310, 200);
    glVertex2f(370, 200);
    glVertex2f(370, 260);
    glVertex2f(310, 260);
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("House Drawing");

    glClearColor(1, 1, 1, 1);
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}