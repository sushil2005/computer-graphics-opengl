/* ============================================================
   Program 3: Midpoint Circle Drawing Algorithm
   Uses 8-way symmetry to plot a full circle.
   ============================================================ */
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>

int xc, yc, r;   // center and radius

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Plot all 8 symmetric points for a given (x, y)
void plotCirclePoints(int xc, int yc, int x, int y) {
    drawPixel(xc + x, yc + y);
    drawPixel(xc - x, yc + y);
    drawPixel(xc + x, yc - y);
    drawPixel(xc - x, yc - y);
    drawPixel(xc + y, yc + x);
    drawPixel(xc - y, yc + x);
    drawPixel(xc + y, yc - x);
    drawPixel(xc - y, yc - x);
}

void Midpoint_Circle(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r;   // initial decision parameter

    plotCirclePoints(xc, yc, x, y);

    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        plotCirclePoints(xc, yc, x, y);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.6, 0.0);   // green circle
    glPointSize(2.0);
    Midpoint_Circle(xc, yc, r);
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    printf("=== Midpoint Circle Drawing Algorithm ===\n");
    printf("Enter center (xc yc) and radius r: ");
    scanf("%d %d %d", &xc, &yc, &r);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Midpoint Circle Drawing Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}