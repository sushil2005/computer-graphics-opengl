/* ============================================================
   Program 1: DDA (Digital Differential Analyzer) Line Drawing
   ============================================================ */
#include <GL/glut.h>
#include <stdio.h>
#include <math.h>

int px0, py0, px1, py1;   // endpoints of the line

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void DDA_Line(int px0, int py0, int px1, int py1) {
    int dx = px1 - px0;
    int dy = py1 - py0;

    // number of steps = larger of |dx| or |dy|
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    // increment in x and y for each step
    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;

    float x = px0, y = py0;
    for (int i = 0; i <= steps; i++) {
        drawPixel((int)round(x), (int)round(y));
        x += xInc;
        y += yInc;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 0.0, 0.0);   // red line
    glPointSize(2.0);
    DDA_Line(px0, py0, px1, py1);
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);   // white background
    gluOrtho2D(0, 500, 0, 500);         // 2D coordinate system
}

int main(int argc, char** argv) {
    printf("=== DDA Line Drawing Algorithm ===\n");
    printf("Enter px0 py0 px1 py1: ");
    scanf("%d %d %d %d", &px0, &py0, &px1, &py1);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("DDA Line Drawing Algorithm");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}