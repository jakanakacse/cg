#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

void plot8(int xc, int yc, int x, int y, int color) {
    putpixel(xc + x, yc + y, color);
    putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);
    putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);
    putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);
    putpixel(xc - y, yc - x, color);
}

void symCircle(int xc, int yc, int r, int color) {
    for (int x = 0; x <= r; x++) {
        int y = round(sqrt((double)r * r - x * x));
        if (x > y) break;
        plot8(xc, yc, x, y, color);
    }
}

void polyCircle(int xc, int yc, int r, int color) {
    for (int x = 0; x <= r; x++) {
        int y = round(sqrt((double)r * r - x * x));
        plot8(xc, yc, x, y, color);
    }
}

void trigCircle(int xc, int yc, int r, int color) {
    for (double angle = 0; angle <= M_PI / 4; angle += 1.0 / r) {
        int x = round(r * cos(angle));
        int y = round(r * sin(angle));
        plot8(xc, yc, x, y, color);
    }
}

int main() {
    int xc, yc, r;
    cout << "Enter center xc yc and radius r: ";
    cin >> xc >> yc >> r;
    if (r <= 0) return 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    int gap = 2 * r + 20;
    symCircle(xc - gap, yc, r, WHITE);
    polyCircle(xc, yc, r, GREEN);
    trigCircle(xc + gap, yc, r, YELLOW);

    getch();
    closegraph();
    return 0;
}
