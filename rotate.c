
#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

#define ll long long

float angle = 45.0;

void rotatePoint(float &x, float &y, float a, float b)
{
    float rad = angle * 3.1416 / 180.0;

    float tx = x - a;
    float ty = y - b;

    float nx = tx * cos(rad) - ty * sin(rad);
    float ny = tx * sin(rad) + ty * cos(rad);

    x = nx + a;
    y = ny + b;
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    float a = 0, b = 0;

    // Original Line
    glColor3f(1, 0, 0);

    glBegin(GL_LINES);
    glVertex2f(-0.8, 0.5);
    glVertex2f(0.8, 0.5);
    glEnd();

    // Rotated Line
    float x1 = -0.8, y1 = 0.5;
    float x2 = 0.8, y2 = 0.5;

    rotatePoint(x1, y1, a, b);
    rotatePoint(x2, y2, a, b);

    glColor3f(0, 0, 1);

    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();

    // Original Triangle
    float tx[] = {-0.5, 0.5, 0};
    float ty[] = {-0.2, -0.2, 0.6};

    glColor3f(1, 0, 0);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 3; i++)
        glVertex2f(tx[i], ty[i]);

    glEnd();

    // Rotated Triangle
    glColor3f(0, 0, 1);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 3; i++)
    {
        float x = tx[i];
        float y = ty[i];

        rotatePoint(x, y, a, b);

        glVertex2f(x, y);
    }

    glEnd();

    // Original Rectangle
    float rx[] = {-0.6, 0.2, 0.2, -0.6};
    float ry[] = {-0.7, -0.7, -0.3, -0.3};

    glColor3f(1, 0, 0);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 4; i++)
        glVertex2f(rx[i], ry[i]);

    glEnd();

    // Rotated Rectangle
    glColor3f(0, 0, 1);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 4; i++)
    {
        float x = rx[i];
        float y = ry[i];

        rotatePoint(x, y, a, b);

        glVertex2f(x, y);
    }

    glEnd();

    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);

    gluOrtho2D(-1, 1, -1, 1);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(700, 700);

    glutCreateWindow("2D Rotation");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
