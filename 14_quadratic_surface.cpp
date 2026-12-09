#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { int x, y; };

Point surface(bool isParaboloid, double p, double t, double a, double b, double c) {
    double x, y, z;
    if (isParaboloid) {
        x = a * p * cos(t);
        y = c * p * p - c / 2;
        z = b * p * sin(t);
    } else {
        x = a * sin(p) * cos(t);
        y = b * sin(p) * sin(t);
        z = c * cos(p);
    }
    int sx = getmaxx() / 2 + round(x - 0.5 * z);
    int sy = getmaxy() / 2 - round(y - 0.5 * z);
    return {sx, sy};
}

void draw(bool isParaboloid, double a, double b, double c, int color) {
    setcolor(color);
    double step = M_PI / 18;
    double phiMax = isParaboloid ? 1.0 : M_PI;

    for (double phi = 0; phi < phiMax; phi += step) {
        for (double th = 0; th < 2 * M_PI; th += step) {
            Point p1 = surface(isParaboloid, phi, th, a, b, c);
            Point p2 = surface(isParaboloid, phi + step, th, a, b, c);
            Point p3 = surface(isParaboloid, phi, th + step, a, b, c);
            line(p1.x, p1.y, p2.x, p2.y);
            line(p1.x, p1.y, p3.x, p3.y);
        }
    }
}

int main() {
    double sr, ea, eb, ec, pa, pb, ph;
    cout << "Sphere r: ";
    cin >> sr;
    cout << "Ellipsoid a b c: ";
    cin >> ea >> eb >> ec;
    cout << "Paraboloid a b height: ";
    cin >> pa >> pb >> ph;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    draw(false, sr, sr, sr, CYAN);
    getch();

    cleardevice();
    draw(false, ea, eb, ec, GREEN);
    getch();

    cleardevice();
    draw(true, pa, pb, ph, YELLOW);

    getch();
    closegraph();
    return 0;
}
