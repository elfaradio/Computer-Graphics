#include <GL/glut.h>
#include <vector>
using namespace std;

struct Point
{
    double x, y;
};

double xmin = 100, ymin = 100;
double xmax = 400, ymax = 400;

vector<Point> polygon =
    {
        {50, 200},
        {250, 450},
        {450, 200},
        {250, 50}};

// Check whether a point is inside
bool inside(Point p, int edge)
{
    if (edge == 0)
        return p.x >= xmin;

    if (edge == 1)
        return p.x <= xmax;

    if (edge == 2)
        return p.y >= ymin;

    return p.y <= ymax;
}

// Find intersection point
Point intersection(Point s, Point p, int edge)
{
    Point result;

    if (edge == 0 || edge == 1)
    {
        if (edge == 0)
            result.x = xmin;
        else
            result.x = xmax;

        result.y = s.y + (p.y - s.y) *
                             (result.x - s.x) / (p.x - s.x);
    }
    else
    {
        if (edge == 2)
            result.y = ymin;
        else
            result.y = ymax;

        result.x = s.x + (p.x - s.x) *
                             (result.y - s.y) / (p.y - s.y);
    }

    return result;
}

// Polygon clipping algorithm
vector<Point> polygonClipping(vector<Point> poly)
{
    for (int edge = 0; edge < 4; edge++)
    {
        vector<Point> output;

        if (poly.empty())
            break;

        Point s = poly.back();

        for (int i = 0; i < poly.size(); i++)
        {
            Point p = poly[i];

            if (inside(s, edge) && inside(p, edge))
            {
                output.push_back(p);
            }
            else if (inside(s, edge) && !inside(p, edge))
            {
                output.push_back(intersection(s, p, edge));
            }
            else if (!inside(s, edge) && inside(p, edge))
            {
                output.push_back(intersection(s, p, edge));
                output.push_back(p);
            }

            s = p;
        }

        poly = output;
    }

    return poly;
}

void drawPolygon(vector<Point> poly)
{
    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < poly.size(); i++)
    {
        glVertex2d(poly[i].x, poly[i].y);
    }

    glEnd();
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

    // Original polygon
    glColor3f(1, 0, 0);
    drawPolygon(polygon);

    // Clipped polygon
    vector<Point> clipped = polygonClipping(polygon);

    glColor3f(0, 0.7, 0);
    glLineWidth(3);
    drawPolygon(clipped);

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Sutherland Hodgman Polygon Clipping");

    glClearColor(1, 1, 1, 1);
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}