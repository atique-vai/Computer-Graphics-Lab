#include <GL/freeglut.h>

#include <iostream>
#include <cmath>
using namespace std;

int x1_, y1_, x2_, y2_, xc,yc,r;

void putPixel(int x, int y) {
    glBegin(GL_POINTS);
        glVertex2i(x, y);
    glEnd();
}

void bresenhamLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int dp = 2*dy-dx;
    do{
        putPixel(x1, y1);
        if(dp < 0){
            x1 = x1+1;
            y1 = y1;
            dp = dp+2*dy;
        }else{
            x1 = x1+1;
            y1 = y1+1;
            dp = dp + 2*dy-2*dx;
        }
    }while(x1 <= x2);
}
void bresenhamCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int d = 3 - 2 * r;
    while (y >= x) {
        // 8-way symmetry
        glBegin(GL_POINTS);
            glVertex2i(xc + x, yc + y);
            glVertex2i(xc + x, yc - y);
            glVertex2i(xc - x, yc + y);
            glVertex2i(xc - x, yc - y);
            glVertex2i(xc + y, yc + x);
            glVertex2i(xc + y, yc - x);
            glVertex2i(xc - y, yc + x);
            glVertex2i(xc - y, yc - x);
        glEnd();

        x++;
        if (d < 0)
            d += 4 * x + 6;
        else {
            y--;
            d += 4 * (x - y) + 10;
        }
    }
}
void drawLineDDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1;
    float y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2i(round(x), round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}
void drawMidpointCircle(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 1 - r;

    while (x <= y) {
        glBegin(GL_POINTS);
            glVertex2i(xc + x, yc + y);
            glVertex2i(xc - x, yc + y);
            glVertex2i(xc + x, yc - y);
            glVertex2i(xc - x, yc - y);
            glVertex2i(xc + y, yc + x);
            glVertex2i(xc - y, yc + x);
            glVertex2i(xc + y, yc - x);
            glVertex2i(xc - y, yc - x);
        glEnd();

        x++;
        if (p < 0)
            p += 2 * x + 1;
        else {
            y--;
            p += 2 * (x - y) + 1;
        }
    }
}

void drawPolynomialCircle(int xc, int yc, int r) {
    float x, y;
    glBegin(GL_POINTS);
    for (x = 0; x <= r / sqrt(2); x++) {
        y = sqrt(r * r - x * x);

        // 8-way symmetry
        glVertex2i(xc + x, yc + y);
        glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y);
        glVertex2i(xc - x, yc - y);
        glVertex2i(xc + y, yc + x);
        glVertex2i(xc - y, yc + x);
        glVertex2i(xc + y, yc - x);
        glVertex2i(xc - y, yc - x);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
//    bresenhamLine(x1_, y1_, x2_, y2_);
//    bresenhamCircle(xc,yc,r);
//    drawLineDDA(x1_,y1_,x2_,y2_);
//    drawMidpointCircle(xc,yc,r);
    drawPolynomialCircle(xc,yc,r);
    glFlush();

}

void init() {
    glClearColor(0, 0, 0, 0);
    glColor3f(1, 1, 1);
    glPointSize(3.0);
    gluOrtho2D(0, 500, 0, 500);  // coordinate system
}

int main(int argc, char** argv) {
//    cout << "Enter (x1, y1): ";
//    cin >> x1_ >> y1_;
//    cout << "Enter (x2, y2): ";
//    cin >> x2_ >> y2_;
    cin >> xc >> yc >> r;
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham Line Drawing (C++)");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
