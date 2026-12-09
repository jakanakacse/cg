#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Rect {
    int x1, y1, x2, y2, z, color;
};

bool cmp(Rect a, Rect b) {
    return a.z < b.z;
}

enum Relation { DISJOINT, SURROUNDING, CONTAINED, INTERSECTING };

Relation classify(Rect p, int x1, int y1, int x2, int y2) {
    if (p.x2 < x1 || p.x1 > x2 || p.y2 < y1 || p.y1 > y2) return DISJOINT;
    if (p.x1 <= x1 && p.x2 >= x2 && p.y1 <= y1 && p.y2 >= y2) return SURROUNDING;
    if (p.x1 >= x1 && p.x2 <= x2 && p.y1 >= y1 && p.y2 <= y2) return CONTAINED;
    return INTERSECTING;
}

void subdivide(int x1, int y1, int x2, int y2, vector<Rect> rcts) {
    if (x1 > x2 || y1 > y2) return;

    vector<Rect> active;
    for (Rect p : rcts) {
        Relation rel = classify(p, x1, y1, x2, y2);
        if (rel == DISJOINT) continue;
        active.push_back(p);
        if (rel == SURROUNDING) break;
    }

    if (active.empty()) return;

    if (active.size() == 1) {
        Rect p = active[0];
        setfillstyle(SOLID_FILL, p.color);
        bar(max(x1, p.x1), max(y1, p.y1), min(x2, p.x2), min(y2, p.y2));
        return;
    }

    if (x1 == x2 && y1 == y2) {
        putpixel(x1, y1, active[0].color);
        return;
    }

    int midX = (x1 + x2) / 2;
    int midY = (y1 + y2) / 2;
    subdivide(x1, y1, midX, midY, active);
    subdivide(midX + 1, y1, x2, midY, active);
    subdivide(x1, midY + 1, midX, y2, active);
    subdivide(midX + 1, midY + 1, x2, y2, active);
}

int main() {
    int n;
    cout << "Number of rectangular polygons: ";
    cin >> n;
    if (n < 1) return 1;

    vector<Rect> rcts(n);
    int palette[] = {RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA};
    for (int i = 0; i < n; i++) {
        cout << "Polygon " << i + 1 << " (x1 y1 x2 y2 z): ";
        cin >> rcts[i].x1 >> rcts[i].y1 >> rcts[i].x2 >> rcts[i].y2 >> rcts[i].z;
        rcts[i].color = palette[i % 6];
    }

    sort(rcts.begin(), rcts.end(), cmp);

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");
    setbkcolor(BLACK);
    cleardevice();

    subdivide(0, 0, getmaxx(), getmaxy(), rcts);

    getch();
    closegraph();
    return 0;
}
