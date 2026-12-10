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

void midpoint(int xc, int yc, int r, int color) {
    int x = 0;
    int y = r;
    int p = 1 - r;

    cout << "Step\t(x, y)\tp\n";
    int step = 1;
    while (x <= y) {
        cout << step++ << "\t(" << x << ", " << y << ")\t" << p << "\n";
        plot8(xc, yc, x, y, color);
        if (p < 0) {
            p += 2 * x + 3;
        } else {
            p += 2 * (x - y) + 5;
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

    midpoint(xc, yc, r, WHITE);

    getch();
    closegraph();
    return 0;
}
