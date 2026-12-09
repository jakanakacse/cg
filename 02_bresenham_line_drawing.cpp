#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

void bresenham(int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int stepX = (x1 < x2) ? 1 : -1;
    int stepY = (y1 < y2) ? 1 : -1;

    bool steep = dy > dx;
    if (steep) swap(dx, dy);

    int d = 2 * dy - dx;
    int dS = 2 * dy;
    int dT = 2 * (dy - dx);
    int x = x1, y = y1;

    cout << "Step\t(x, y)\td\n";
    for (int i = 0; i <= dx; i++) {
        cout << i + 1 << "\t(" << x << ", " << y << ")\t" << d << "\n";
        putpixel(x, y, color);

        if (steep) y += stepY;
        else x += stepX;

        if (d < 0) {
            d += dS; 
        } else {
            if (steep) x += stepX;
            else y += stepY;
            d += dT;
        }
    }
}

int main() {
    int x1, y1, x2, y2;
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1 >> y1 >> x2 >> y2;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    bresenham(x1, y1, x2, y2, WHITE);

    getch();
    closegraph();
    return 0;
}