#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { double x, y; };

void drawPoly(vector<Point> poly, int color) {
    setcolor(color);
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        line(round(poly[i].x), round(poly[i].y), round(poly[(i + 1) % n].x), round(poly[(i + 1) % n].y));
    }
}

bool inside(Point p, int edge, double bound) {
    if (edge == 0) return p.x >= bound;
    if (edge == 1) return p.x <= bound;
    if (edge == 2) return p.y >= bound;
    return p.y <= bound;
}

Point intersect(Point p1, Point p2, int edge, double bound) {
    double t = (edge < 2) ? (bound - p1.x) / (p2.x - p1.x) : (bound - p1.y) / (p2.y - p1.y);
    return {p1.x + t * (p2.x - p1.x), p1.y + t * (p2.y - p1.y)};
}

vector<Point> clipEdge(vector<Point> poly, int edge, double bound) {
    vector<Point> out;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        Point p1 = poly[i], p2 = poly[(i + 1) % n];
        bool in1 = inside(p1, edge, bound);
        bool in2 = inside(p2, edge, bound);

        if (in1 && in2) {
            out.push_back(p2);
        } else if (in1 && !in2) {
            out.push_back(intersect(p1, p2, edge, bound));
        } else if (!in1 && in2) {
            out.push_back(intersect(p1, p2, edge, bound));
            out.push_back(p2);
        }
    }
    return out;
}

int main() {
    int n;
    cout << "Vertices: ";
    cin >> n;
    if (n < 3) return 1;

    vector<Point> poly(n);
    cout << "Enter (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> poly[i].x >> poly[i].y;
    }

    double xmin, ymin, xmax, ymax;
    cout << "Window xmin ymin xmax ymax: ";
    cin >> xmin >> ymin >> xmax >> ymax;

    vector<Point> clipped = poly;
    clipped = clipEdge(clipped, 0, xmin);
    clipped = clipEdge(clipped, 1, xmax);
    clipped = clipEdge(clipped, 2, ymin);
    clipped = clipEdge(clipped, 3, ymax);

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);
    drawPoly(poly, LIGHTGRAY);
    drawPoly(clipped, GREEN);

    getch();
    closegraph();
    return 0;
}
