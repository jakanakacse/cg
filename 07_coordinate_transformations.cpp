#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int originX, originY;

void drawLine(double x1, double y1, double x2, double y2) {
    line(originX + round(x1), originY - round(y1), originX + round(x2), originY - round(y2));
}

void translate(double tx, double ty, double m[3][3]) {
    m[0][2] = tx;
    m[1][2] = ty;
}

void rotate(double angle, double m[3][3]) {
    double rad = angle * M_PI / 180.0;
    double c = cos(rad), s = sin(rad);
    m[0][0] = c;  m[0][1] = -s;
    m[1][0] = s;  m[1][1] = c;
}

void scale(double sx, double sy, double m[3][3]) {
    m[0][0] = sx;
    m[1][1] = sy;
}

void multiply(double m[3][3], double x, double y, double& rx, double& ry) {
    rx = m[0][0] * x + m[0][1] * y + m[0][2];
    ry = m[1][0] * x + m[1][1] * y + m[1][2];
}

void drawAxes(double m[3][3], int color) {
    setcolor(color);
    double x1, y1, x2, y2;
    multiply(m, -200, 0, x1, y1);
    multiply(m, 200, 0, x2, y2);
    drawLine(x1, y1, x2, y2);
    multiply(m, 0, -200, x1, y1);
    multiply(m, 0, 200, x2, y2);
    drawLine(x1, y1, x2, y2);
}

void printMatrix(double m[3][3]) {
    cout << "Inverse Transformation Matrix:\n";
    for (int i = 0; i < 3; i++) {
        cout << "[ ";
        for (int j = 0; j < 3; j++) {
            cout << m[i][j] << "\t";
        }
        cout << "]\n";
    }
}

int main() {
    double x, y;
    cout << "Enter point P(x, y): ";
    cin >> x >> y;

    int choice;
    cout << "1. Translate Axes\n2. Rotate Axes\n3. Scale Axes\nChoice: ";
    cin >> choice;

    double coordX, coordY, invX, invY;
    double m[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    double v[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};

    if (choice == 1) {
        double tx, ty;
        cout << "Enter tx ty: ";
        cin >> tx >> ty;
        coordX = x - tx;
        coordY = y - ty;
        translate(tx, ty, m);
        translate(-tx, -ty, v);
    } else if (choice == 2) {
        double angle;
        cout << "Enter angle (deg): ";
        cin >> angle;
        double rad = angle * M_PI / 180.0;
        double c = cos(rad), s = sin(rad);
        coordX = x * c + y * s;
        coordY = -x * s + y * c;
        rotate(angle, m);
        rotate(-angle, v);
    } else if (choice == 3) {
        double sx, sy;
        cout << "Enter sx sy: ";
        cin >> sx >> sy;
        coordX = x / sx;
        coordY = y / sy;
        scale(sx, sy, m);
        scale(1.0 / sx, 1.0 / sy, v);
    } else return 1;

    printMatrix(v);
    multiply(v, x, y, invX, invY);

    cout << "New coordinates (axis transform): (" << coordX << ", " << coordY << ")\n";
    cout << "Inverse object transform check:   (" << invX << ", " << invY << ")\n";

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    originX = getmaxx() / 2;
    originY = getmaxy() / 2;

    setcolor(DARKGRAY);
    drawLine(-300, 0, 300, 0);
    drawLine(0, -300, 0, 300);

    drawAxes(m, GREEN);
    setcolor(YELLOW);
    circle(originX + round(x), originY - round(y), 4);
    outtextxy(originX + round(x) + 8, originY - round(y), (char*)"P");

    getch();
    closegraph();
    return 0;
}
