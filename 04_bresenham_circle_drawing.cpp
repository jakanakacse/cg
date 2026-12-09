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

void bresenham(int xc, int yc, int r, int color) {
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    cout << "Step\t(x, y)\td\n";
    int step = 1;
    while (x <= y) {
        cout << step++ << "\t(" << x << ", " << y << ")\t" << d << "\n";
        plot8(xc, yc, x, y, color);
        if (d < 0) {
            d += 4 * x + 6;
        } else {
            d += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

int main() {
    int xc, yc, r;
    cout << "Enter center xc yc and radius r: ";
    cin >> xc >> yc >> r;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    bresenham(xc, yc, r, WHITE);

    getch();
    closegraph();
    return 0;
}
