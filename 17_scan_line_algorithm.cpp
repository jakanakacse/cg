#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { int x, y; };
struct Edge  { 
    int ymax; 
    double x, dx; 
};

bool cmp(Edge a, Edge b) {
    return a.x < b.x;
}

void scanLineFill(vector<Point> poly, int color) {
    int n = poly.size();
    int minY = poly[0].y, maxY = poly[0].y;
    for (Point p : poly) {
        minY = min(minY, p.y);
        maxY = max(maxY, p.y);
    }

    map<int, vector<Edge>> ET;
    for (int i = 0; i < n; i++) {
        Point p1 = poly[i], p2 = poly[(i + 1) % n];
        if (p1.y == p2.y) continue;
        if (p1.y > p2.y) swap(p1, p2);
        double dx = (double)(p2.x - p1.x) / (p2.y - p1.y);
        ET[p1.y].push_back({p2.y, (double)p1.x, dx});
    }

    vector<Edge> AET;
    setcolor(color);

    for (int y = minY; y <= maxY; y++) {
        for (int i = AET.size() - 1; i >= 0; i--) {
            if (AET[i].ymax == y) AET.erase(AET.begin() + i);
        }
        for (Edge e : ET[y]) AET.push_back(e);
        sort(AET.begin(), AET.end(), cmp);

        for (int i = 0; i + 1 < (int)AET.size(); i += 2) {
            line(round(AET[i].x), y, round(AET[i + 1].x), y);
        }

        for (Edge& e : AET) e.x += e.dx;
    }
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

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    scanLineFill(poly, YELLOW);

    setcolor(RED);
    for (int i = 0; i < n; i++) {
        line(poly[i].x, poly[i].y, poly[(i + 1) % n].x, poly[(i + 1) % n].y);
    }

    getch();
    closegraph();
    return 0;
}
