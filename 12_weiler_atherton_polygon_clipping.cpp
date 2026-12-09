#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

struct Point { double x, y; };
struct Node  { Point pt; bool inter, enter, vis; int link; };
struct Hit   { double t; int id; Point pt; bool enter; };

bool cmp(Hit a, Hit b) {
    return a.t < b.t;
}

void drawPoly(vector<Point> poly, int color) {
    setcolor(color);
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        line(round(poly[i].x), round(poly[i].y), round(poly[(i + 1) % n].x), round(poly[(i + 1) % n].y));
    }
}

double polyArea(vector<Point> poly) {
    double sum = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        int next = (i + 1) % n;
        sum += poly[i].x * poly[next].y - poly[next].x * poly[i].y;
    }
    return sum / 2.0;
}

bool inPoly(Point p, vector<Point> poly) {
    bool in = false;
    int n = poly.size();
    for (int i = 0, j = n - 1; i < n; j = i++) {
        if (((poly[i].y > p.y) != (poly[j].y > p.y)) &&
            p.x < (poly[j].x - poly[i].x) * (p.y - poly[i].y) / (poly[j].y - poly[i].y) + poly[i].x) {
            in = !in;
        }
    }
    return in;
}

int main() {
    int n;
    cout << "Vertices: ";
    cin >> n;
    if (n < 3) return 1;

    vector<Point> subj(n);
    cout << "Enter (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> subj[i].x >> subj[i].y;
    }

    double xmin, ymin, xmax, ymax;
    cout << "Window xmin ymin xmax ymax: ";
    cin >> xmin >> ymin >> xmax >> ymax;

    vector<Point> clip = {{xmin, ymin}, {xmax, ymin}, {xmax, ymax}, {xmin, ymax}};
    if (polyArea(subj) < 0) reverse(subj.begin(), subj.end());

    vector<vector<Hit>> subjHits(n), clipHits(4);
    int hits = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 4; j++) {
            Point a = subj[i], b = subj[(i + 1) % n];
            Point q = clip[j], r = clip[(j + 1) % 4];
            double den = (b.x - a.x) * (r.y - q.y) - (b.y - a.y) * (r.x - q.x);
            if (fabs(den) < 1e-9) continue;

            double t = ((q.x - a.x) * (r.y - q.y) - (q.y - a.y) * (r.x - q.x)) / den;
            double u = ((q.x - a.x) * (b.y - a.y) - (q.y - a.y) * (b.x - a.x)) / den;
            if (t <= 1e-9 || t >= 1 - 1e-9 || u <= 1e-9 || u >= 1 - 1e-9) continue;

            Point p = {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
            subjHits[i].push_back({t, hits, p, den < 0});
            clipHits[j].push_back({u, hits, p, den < 0});
            hits++;
        }
    }

    vector<Node> subjNodes, clipNodes;
    vector<int> subjPos(hits), clipPos(hits);

    for (int i = 0; i < n; i++) {
        subjNodes.push_back({subj[i], false, false, false, -1});
        sort(subjHits[i].begin(), subjHits[i].end(), cmp);
        for (Hit h : subjHits[i]) {
            subjPos[h.id] = subjNodes.size();
            subjNodes.push_back({h.pt, true, h.enter, false, -1});
        }
    }
    for (int j = 0; j < 4; j++) {
        clipNodes.push_back({clip[j], false, false, false, -1});
        sort(clipHits[j].begin(), clipHits[j].end(), cmp);
        for (Hit h : clipHits[j]) {
            clipPos[h.id] = clipNodes.size();
            clipNodes.push_back({h.pt, true, h.enter, false, -1});
        }
    }
    for (int id = 0; id < hits; id++) {
        subjNodes[subjPos[id]].link = clipPos[id];
        clipNodes[clipPos[id]].link = subjPos[id];
    }

    vector<vector<Point>> result;
    if (hits == 0) {
        if (inPoly(subj[0], clip)) result.push_back(subj);
        else if (inPoly(clip[0], subj)) result.push_back(clip);
    } else {
        for (int start = 0; start < (int)subjNodes.size(); start++) {
            if (!subjNodes[start].inter || !subjNodes[start].enter || subjNodes[start].vis) continue;
            vector<Point> poly;
            int idx = start;
            bool onSubj = true;

            while (poly.size() <= subjNodes.size() + clipNodes.size()) {
                if (onSubj) {
                    if (idx == start && !poly.empty()) break;
                    subjNodes[idx].vis = true;
                    poly.push_back(subjNodes[idx].pt);
                    if (subjNodes[idx].inter && !subjNodes[idx].enter) {
                        idx = (subjNodes[idx].link + 1) % clipNodes.size();
                        onSubj = false;
                    } else {
                        idx = (idx + 1) % subjNodes.size();
                    }
                } else {
                    if (clipNodes[idx].inter && clipNodes[idx].enter) {
                        idx = clipNodes[idx].link;
                        onSubj = true;
                    } else {
                        poly.push_back(clipNodes[idx].pt);
                        idx = (idx + 1) % clipNodes.size();
                    }
                }
            }
            if (poly.size() >= 3) result.push_back(poly);
        }
    }

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    drawPoly(clip, WHITE);
    drawPoly(subj, LIGHTGRAY);
    for (vector<Point> poly : result) {
        drawPoly(poly, GREEN);
    }

    getch();
    closegraph();
    return 0;
}
