
#include <bits/stdc++.h>
#include <GL/glut.h>
using namespace std;

float sx = 2, sy = 2;
float a = 2, b = 2;

void scalePoint(float &x, float &y)
{
    x = a + sx * (x - a);
    y = b + sy * (y - b);
}

void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416 / 180;

        float x = cx + r * cos(angle);
        float y = cy + r * sin(angle);

        glVertex2f(x, y);
    }

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Fixed Point
    glColor3f(0, 0, 0);
    glPointSize(7);

    glBegin(GL_POINTS);
    glVertex2f(a, b);
    glEnd();

    // Original Circle
    glColor3f(1, 0, 0);
    drawCircle(3, 3, 0.5);

    // Magnified Circle
    glColor3f(0, 0, 1);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416 / 180;

        float x = 3 + 0.5 * cos(angle);
        float y = 3 + 0.5 * sin(angle);

        scalePoint(x, y);

        glVertex2f(x, y);
    }

    glEnd();

    // Original Triangle
    float tx[] = {3, 5, 4};
    float ty[] = {3, 3, 5};

    glColor3f(1, 0, 0);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 3; i++)
        glVertex2f(tx[i], ty[i]);

    glEnd();

    // Magnified Triangle
    glColor3f(0, 0, 1);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 3; i++)
    {
        float x = tx[i], y = ty[i];

        scalePoint(x, y);

        glVertex2f(x, y);
    }

    glEnd();

    // Original Rectangle
    float rx[] = {3, 5, 5, 3};
    float ry[] = {1, 1, 2, 2};

    glColor3f(1, 0, 0);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 4; i++)
        glVertex2f(rx[i], ry[i]);

    glEnd();

    // Magnified Rectangle
    glColor3f(0, 0, 1);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 4; i++)
    {
        float x = rx[i], y = ry[i];

        scalePoint(x, y);

        glVertex2f(x, y);
    }

    glEnd();

    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);

    gluOrtho2D(-1, 12, -1, 12);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(700, 700);

    glutCreateWindow("2D Scaling");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
