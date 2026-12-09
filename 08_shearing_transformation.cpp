#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

int originX, originY;

void drawLine(double x1, double y1, double x2, double y2) {
    line(originX + round(x1), originY - round(y1), originX + round(x2), originY - round(y2));
}

void drawRect(double x[], double y[], double hx, double hy, int color) {
    setcolor(color);
    double rx[4], ry[4];
    for (int i = 0; i < 4; i++) {
        rx[i] = x[i] + hx * y[i];
        ry[i] = y[i] + hy * x[i];
    }
    for (int i = 0; i < 4; i++) {
        drawLine(rx[i], ry[i], rx[(i + 1) % 4], ry[(i + 1) % 4]);
    }
}

void printMatrix(string label, double hx, double hy) {
    cout << label << ":\n";
    cout << "[ 1   " << hx << "  0 ]\n";
    cout << "[ " << hy << "  1   0 ]\n";
    cout << "[ 0   0   1 ]\n\n";
}

int main() {
    double xmin, ymin, xmax, ymax;
    cout << "Enter rectangle xmin ymin xmax ymax: ";
    cin >> xmin >> ymin >> xmax >> ymax;

    double hx, hy;
    cout << "Enter shear factors hx hy: ";
    cin >> hx >> hy;

    printMatrix("X-Shear Matrix", hx, 0);
    printMatrix("Y-Shear Matrix", 0, hy);
    printMatrix("Combined XY-Shear Matrix", hx, hy);

    double x[] = {xmin, xmax, xmax, xmin};
    double y[] = {ymin, ymin, ymax, ymax};

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    originX = getmaxx() / 2;
    originY = getmaxy() / 2;

    setcolor(DARKGRAY);
    drawLine(-300, 0, 300, 0);
    drawLine(0, -300, 0, 300);

    drawRect(x, y, 0, 0, WHITE);
    drawRect(x, y, hx, 0, GREEN);
    drawRect(x, y, 0, hy, CYAN);
    drawRect(x, y, hx, hy, YELLOW);

    getch();
    closegraph();
    return 0;
}
