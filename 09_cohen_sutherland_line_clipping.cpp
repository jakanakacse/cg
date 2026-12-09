#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { 
    double x, y; 
};
struct Line  { 
    Point p1, p2; 
};

int LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
double xmin, ymin, xmax, ymax;

int code(Point p) {
    int c = 0;
    if (p.x < xmin) c |= LEFT;
    else if (p.x > xmax) c |= RIGHT;
    if (p.y < ymin) c |= BOTTOM;
    else if (p.y > ymax) c |= TOP;
    return c;
}

void printBits(int c) {
    for (int i = 3; i >= 0; i--) {
        cout << ((c >> i) & 1);
    }
}

void clipLine(Point p1, Point p2) {
    int c1 = code(p1);
    int c2 = code(p2);
    bool accept = false;
    bool clipped = false;

    cout << "Codes: P1=";
    printBits(c1);
    cout << " P2=";
    printBits(c2);
    cout << " -> ";

    while (true) {
        if ((c1 | c2) == 0) {
            accept = true;
            break;
        }
        if (c1 & c2) break;
        clipped = true;

        int out = (c1) ? c1 : c2;
        Point p;

        if (out & (TOP | BOTTOM)) {
            p.y = (out & TOP) ? ymax : ymin;
            p.x = p1.x + (p2.x - p1.x) * (p.y - p1.y) / (p2.y - p1.y);
        } else {
            p.x = (out & RIGHT) ? xmax : xmin;
            p.y = p1.y + (p2.y - p1.y) * (p.x - p1.x) / (p2.x - p1.x);
        }

        if (out == c1) {
            p1 = p;
            c1 = code(p1);
        } else {
            p2 = p;
            c2 = code(p2);
        }
    }

    if (accept && !clipped) cout << "Accepted\n";
    else if (accept) cout << "Partially clipped\n";
    else cout << "Rejected\n";

    if (accept) {
        setcolor(GREEN);
        line(round(p1.x), round(p1.y), round(p2.x), round(p2.y));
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
