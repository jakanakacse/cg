#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int originX, originY;
double m[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
double x[3], y[3], rx[3], ry[3];

void drawLine(double x1, double y1, double x2, double y2) {
    line(originX + round(x1), originY - round(y1), originX + round(x2), originY - round(y2));
}

void drawTri(double px[], double py[], int color) {
    setcolor(color);
    for (int i = 0; i < 3; i++) {
        drawLine(px[i], py[i], px[(i + 1) % 3], py[(i + 1) % 3]);
    }
}

void translate(double tx, double ty) {
    m[0][2] = tx;
    m[1][2] = ty;
}

void rotate(double angle, double xp, double yp) {
    double rad = angle * M_PI / 180.0;
    double c = cos(rad), s = sin(rad);
    m[0][0] = c;  m[0][1] = -s;  m[0][2] = xp * (1 - c) + yp * s;
    m[1][0] = s;  m[1][1] = c;   m[1][2] = yp * (1 - c) - xp * s;
}

void scale(double sx, double sy) {
    m[0][0] = sx;
    m[1][1] = sy;
}

void multiply() {
    for (int i = 0; i < 3; i++) {
        rx[i] = m[0][0] * x[i] + m[0][1] * y[i] + m[0][2];
        ry[i] = m[1][0] * x[i] + m[1][1] * y[i] + m[1][2];
    }
}

void printMatrix() {
    cout << "Transformation Matrix:\n";
    for (int i = 0; i < 3; i++) {
        cout << "[ ";
        for (int j = 0; j < 3; j++) {
            cout << m[i][j] << "\t";
        }
        cout << "]\n";
    }
}

int main() {
    cout << "Enter 3 triangle vertices (x y):\n";
    for (int i = 0; i < 3; i++) {
        cin >> x[i] >> y[i];
    }

    int choice;
    cout << "1. Translation\n2. Rotation (Origin)\n3. Rotation (Pivot)\n4. Scaling\nChoice: ";
    cin >> choice;

    if (choice == 1) {
        double tx, ty;
        cout << "Enter tx ty: ";
        cin >> tx >> ty;
        translate(tx, ty);
    } else if (choice == 2) {
        double angle;
        cout << "Enter angle (deg): ";
        cin >> angle;
        rotate(angle, 0, 0);
    } else if (choice == 3) {
        double angle, xp, yp;
        cout << "Enter angle (deg) and pivot xp yp: ";
        cin >> angle >> xp >> yp;
        rotate(angle, xp, yp);
    } else if (choice == 4) {
        double sx, sy;
        cout << "Enter sx sy: ";
        cin >> sx >> sy;
        scale(sx, sy);
    } else return 1;

    printMatrix();
    multiply();

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    originX = getmaxx() / 2;
    originY = getmaxy() / 2;

    setcolor(DARKGRAY);
    drawLine(-300, 0, 300, 0);
    drawLine(0, -300, 0, 300);

    drawTri(x, y, WHITE);
    drawTri(rx, ry, GREEN);

    getch();
    closegraph();
    return 0;
}
