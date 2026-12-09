#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

void drawBezier(double x[4], double y[4], int color) {
    setcolor(YELLOW);
    for (int i = 0; i < 4; i++) {
        circle(round(x[i]), round(y[i]), 3);
        if (i > 0) line(round(x[i - 1]), round(y[i - 1]), round(x[i]), round(y[i]));
    }

    for (double t = 0; t <= 1.0; t += 0.001) {
        double u = 1.0 - t;
        double b0 = u * u * u;
        double b1 = 3 * t * u * u;
        double b2 = 3 * t * t * u;
        double b3 = t * t * t;
        double px = b0 * x[0] + b1 * x[1] + b2 * x[2] + b3 * x[3];
        double py = b0 * y[0] + b1 * y[1] + b2 * y[2] + b3 * y[3];
        putpixel(round(px), round(py), color);
    }
}

int main() {
    double x[4], y[4];
    cout << "Enter 4 control points (x y):\n";
    for (int i = 0; i < 4; i++) {
        cin >> x[i] >> y[i];
    }

    int idx;
    double nx, ny;
    cout << "Index (0-3) to move and new (x y): ";
    cin >> idx >> nx >> ny;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    drawBezier(x, y, WHITE);
    x[idx] = nx;
    y[idx] = ny;
    drawBezier(x, y, GREEN);

    getch();
    closegraph();
    return 0;
}
