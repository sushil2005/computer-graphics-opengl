
 
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>

int px0, py0, px1, py1;

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void Bresenham_Line(int px0, int py0, int px1, int py1) {
    int dx = abs(px1 - px0);
    int dy = abs(py1 - py0);

    int sx = (px1 > px0) ? 1 : -1;   // step direction for x
    int sy = (py1 > py0) ? 1 : -1;   // step direction for y

    int x = px0, y = py0;

    if (dx > dy) {
        int p = 2 * dy - dx;             // initial decision parameter
        for (int i = 0; i <= dx; i++) {
            drawPixel(x, y);
            x += sx;
            if (p >= 0) {
                y += sy;
                p += 2 * (dy - dx);
            } else {
                p += 2 * dy;
            }
        }
    } else {
        
        int p = 2 * dx - dy;
        for (int i = 0; i <= dy; i++) {
            drawPixel(x, y);
            y += sy;
            if (p >= 0) {
                x += sx;
                p += 2 * (dx - dy);
            } else {
                p += 2 * dx;
            }
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.0, 1.0);   // blue line
    glPointSize(5.0);
    Bresenham_Line(px0, py0, px1, py1);
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    printf("=== Bresenham's Line Drawing Algorithm ===\n");
    printf("Enter px0 py0 px1 py1: ");
    scanf("%d %d %d %d", &px0, &py0, &px1, &py1);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Bresenham's Line Drawing Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}