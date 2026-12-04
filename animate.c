#include <GL/glut.h>
using namespace std;

float x = 0;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(0, 0, 1);

    glBegin(GL_QUADS);
    glVertex2f(x, 100);
    glVertex2f(x + 100, 100);
    glVertex2f(x + 100, 200);
    glVertex2f(x, 200);
    glEnd();

    glutSwapBuffers();
}

void update(int value)
{
    x = x + 2;

    if (x > 500)
    {
        x = -100;
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Moving Rectangle");

    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);

    glutMainLoop();

    return 0;
}