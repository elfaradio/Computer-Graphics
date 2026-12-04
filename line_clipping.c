#include <GL/glut.h>
using namespace std;

const int INSIDE = 0;
const int LEFT = 1;
const int RIGHT = 2;
const int BOTTOM = 4;
const int TOP = 8;

double xmin = 100, ymin = 100;
double xmax = 400, ymax = 400;

int regionCode(double x, double y)
{
    int code = INSIDE;

    if (x < xmin)
        code |= LEFT;
    else if (x > xmax)
        code |= RIGHT;

    if (y < ymin)
        code |= BOTTOM;
    else if (y > ymax)
        code |= TOP;

    return code;
}

void lineClipping(double x1, double y1,
                  double x2, double y2)
{
    int code1 = regionCode(x1, y1);
    int code2 = regionCode(x2, y2);

    bool accept = false;

    while (true)
    {
        if (code1 == 0 && code2 == 0)
        {
            accept = true;
            break;
        }
        else if (code1 & code2)
        {
            break;
        }
        else
        {
            double x, y;

            int code;

            if (code1 != 0)
                code = code1;
            else
                code = code2;

            if (code & TOP)
            {
                x = x1 + (x2 - x1) *
                             (ymax - y1) / (y2 - y1);
                y = ymax;
            }
            else if (code & BOTTOM)
            {
                x = x1 + (x2 - x1) *
                             (ymin - y1) / (y2 - y1);
                y = ymin;
            }
            else if (code & RIGHT)
            {
                y = y1 + (y2 - y1) *
                             (xmax - x1) / (x2 - x1);
                x = xmax;
            }
            else
            {
                y = y1 + (y2 - y1) *
                             (xmin - x1) / (x2 - x1);
                x = xmin;
            }

            if (code == code1)
            {
                x1 = x;
                y1 = y;
                code1 = regionCode(x1, y1);
            }
            else
            {
                x2 = x;
                y2 = y;
                code2 = regionCode(x2, y2);
            }
        }
    }

    if (accept)
    {
        glColor3f(0, 0.7, 0);
        glLineWidth(3);

        glBegin(GL_LINES);
        glVertex2d(x1, y1);
        glVertex2d(x2, y2);
        glEnd();
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Clipping window
    glColor3f(0, 0, 0);
    glLineWidth(2);

    glBegin(GL_LINE_LOOP);
    glVertex2d(xmin, ymin);
    glVertex2d(xmax, ymin);
    glVertex2d(xmax, ymax);
    glVertex2d(xmin, ymax);
    glEnd();

    // Original line
    glColor3f(1, 0, 0);

    glBegin(GL_LINES);
    glVertex2d(50, 150);
    glVertex2d(450, 350);
    glEnd();

    // Clipped line
    lineClipping(50, 150, 450, 350);

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Cohen Sutherland Line Clipping");

    glClearColor(1, 1, 1, 1);
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}