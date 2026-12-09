#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Vertex {
    double x, y, z;
};

struct Triangle {
    Vertex a, b, c;
    int color;
};

vector<vector<double>> zBuffer;

double getarea(Vertex p, Vertex q, Vertex r) {
    return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);
}

void draw(Vertex a, Vertex b, Vertex c, int color) {
    int minX = max(0, (int)floor(min({a.x, b.x, c.x})));
    int maxX = min(getmaxx(), (int)ceil(max({a.x, b.x, c.x})));
    int minY = max(0, (int)floor(min({a.y, b.y, c.y})));
    int maxY = min(getmaxy(), (int)ceil(max({a.y, b.y, c.y})));

    double area = getarea(a, b, c);
    if (fabs(area) < 1e-9) return;

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            Vertex p = {(double)x, (double)y, 0};
            double u = getarea(p, b, c) / area;
            double v = getarea(p, c, a) / area;
            double w = 1.0 - u - v;

            if (u >= 0 && v >= 0 && w >= 0) {
                double z = u * a.z + v * b.z + w * c.z;
                if (z < zBuffer[y][x]) {
                    zBuffer[y][x] = z;
                    putpixel(x, y, color);
                }
            }
        }
    }
}

int main() {
    int n;
    cout << "Number of overlapping triangles (>= 2): ";
    cin >> n;
    if (n < 2) return 1;

    vector<Triangle> triangles(n);
    int palette[] = {RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA};
    for (int i = 0; i < n; i++) {
        cout << "Triangle " << i + 1 << " (x1 y1 z1 x2 y2 z2 x3 y3 z3): ";
        cin >> triangles[i].a.x >> triangles[i].a.y >> triangles[i].a.z
            >> triangles[i].b.x >> triangles[i].b.y >> triangles[i].b.z
            >> triangles[i].c.x >> triangles[i].c.y >> triangles[i].c.z;
        triangles[i].color = palette[i % 6];
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    zBuffer.assign(getmaxy() + 1, vector<double>(getmaxx() + 1, 1e9));
    for (Triangle t : triangles) {
        draw(t.a, t.b, t.c, t.color);
    }

    getch();
    closegraph();
    return 0;
}
