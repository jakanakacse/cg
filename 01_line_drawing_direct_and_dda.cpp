#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

void directLine(int x1, int y1, int x2, int y2, int color) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    double m = (dx) ? dy / dx : 0;
    double b = y1 - m * x1;

    if (abs(dx) >= abs(dy)) {
        for (int x = min(x1, x2); x <= max(x1, x2); x++) {
            int y = round(m * x + b);
            putpixel(x, y, color);
        }
    } else {
        for (int y = min(y1, y2); y <= max(y1, y2); y++) {
            int x = (dx) ? round((y - b) / m) : x1;
            putpixel(x, y, color);
        }
    }
}

void dda(int x1, int y1, int x2, int y2, int color) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));

    double xInc = (steps) ? dx / steps : 0;
    double yInc = (steps) ? dy / steps : 0;
    double x = x1;
    double y = y1;

    for (int i = 0; i <= steps; i++) {
        putpixel(round(x), round(y), color);
        x += xInc;
        y += yInc;
    }
}

int main() {
    int x1, y1, x2, y2;
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x1 >> y1 >> x2 >> y2;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    directLine(x1, y1, x2, y2, WHITE);
    dda(x1, y1 + 50, x2, y2 + 50, YELLOW);

    getch();
    closegraph();
    return 0;
}