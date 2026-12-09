#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { double x, y; };
struct Line  { Point p1, p2; };

double xmin, ymin, xmax, ymax;

void clipLine(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double p[] = {-dx, dx, -dy, dy};
    double q[] = {p1.x - xmin, xmax - p1.x, p1.y - ymin, ymax - p1.y};

    double u1 = 0.0, u2 = 1.0;

    cout << "p = [" << p[0] << ", " << p[1] << ", " << p[2] << ", " << p[3] << "]\n";
    cout << "q = [" << q[0] << ", " << q[1] << ", " << q[2] << ", " << q[3] << "]\n\n";

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0 && q[i] < 0) return;
        if (p[i] < 0) u1 = max(u1, q[i] / p[i]);
        else if (p[i] > 0) u2 = min(u2, q[i] / p[i]);
    }

    if (u1 <= u2) {
        setcolor(GREEN);
        line(round(p1.x + u1 * dx), round(p1.y + u1 * dy), round(p1.x + u2 * dx), round(p1.y + u2 * dy));
    }
}

int main() {
    cout << "Enter window xmin ymin xmax ymax: ";
    cin >> xmin >> ymin >> xmax >> ymax;

    int n;
    cout << "Number of lines: ";
    cin >> n;

    vector<Line> lines(n);
    for (int i = 0; i < n; i++) {
        cout << "Line " << i + 1 << " (x1 y1 x2 y2): ";
        cin >> lines[i].p1.x >> lines[i].p1.y >> lines[i].p2.x >> lines[i].p2.y;
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    for (Line l : lines) {
        setcolor(RED);
        line(round(l.p1.x), round(l.p1.y), round(l.p2.x), round(l.p2.y));
        clipLine(l.p1, l.p2);
    }

    getch();
    closegraph();
    return 0;
}
