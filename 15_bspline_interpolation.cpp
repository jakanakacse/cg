#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point {
    double x, y;
};

vector<double> knots;

double basis(int i, int k, double u) {
    if (k == 1) return (u >= knots[i] && u < knots[i + 1]) ? 1.0 : 0.0;
    double d1 = knots[i + k - 1] - knots[i];
    double d2 = knots[i + k] - knots[i + 1];
    double c1 = (d1) ? ((u - knots[i]) / d1) * basis(i, k - 1, u) : 0.0;
    double c2 = (d2) ? ((knots[i + k] - u) / d2) * basis(i + 1, k - 1, u) : 0.0;
    return c1 + c2;
}

void drawBSpline(vector<Point> pts, int k, int color) {
    int n = pts.size();
    knots.resize(n + k);
    for (int i = 0; i < n + k; i++) {
        knots[i] = i;
    }

    for (double u = knots[k - 1]; u < knots[n]; u += 0.001) {
        double x = 0, y = 0;
        for (int i = 0; i < n; i++) {
            double b = basis(i, k, u);
            x += b * pts[i].x;
            y += b * pts[i].y;
        }
        putpixel(round(x), round(y), color);
    }
}

int main() {
    int n, k1, k2;
    cout << "Number of control points: ";
    cin >> n;

    vector<Point> pts(n);
    cout << "Enter (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> pts[i].x >> pts[i].y;
    }

    cout << "Enter two orders k1 and k2 (2 <= k <= n): ";
    cin >> k1 >> k2;
    if (k1 < 2 || k1 > n || k2 < 2 || k2 > n) return 1;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    setcolor(RED);
    for (int i = 0; i < n - 1; i++) {
        line(round(pts[i].x), round(pts[i].y), round(pts[i + 1].x), round(pts[i + 1].y));
    }
    for (int i = 0; i < n; i++) {
        circle(round(pts[i].x), round(pts[i].y), 3);
    }

    drawBSpline(pts, k1, YELLOW);
    drawBSpline(pts, k2, CYAN);

    getch();
    closegraph();
    return 0;
}
