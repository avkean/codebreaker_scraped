#include <bits/stdc++.h>
using namespace std;


struct Point {
    double x, y;
    Point() {}
    Point(double x, double y): x(x), y(y) {}

    Point operator+=(const Point& p) {
        x += p.x; y += p.y;
    }
    Point operator-=(const Point& p) {
        x -= p.x; y -= p.y;
    }
    Point operator*=(double s) {
        x *= s; y *= s;
    }
    Point operator+(const Point& p) const {
        return {x + p.x, y + p.y};
    }
    Point operator-(const Point& p) const {
        return {x - p.x, y - p.y};
    }
    Point operator*(double s) const {
        return {s * x, s * y};
    }
    double abs() const {
        return hypot(x, y);
    }
    double mag2() const {
        return dot(*this);
    }
    double dot(const Point& p) const {
        return x * p.x + y * p.y;
    }
    double cross(const Point& p) const {
        return x * p.y - y * p.x;
    }
    Point rotleft() const {
        return {-y, x};
    }
};


struct Seg {
    Point p, q, v, w;
    double m;
    Seg(const Point& p, const Point& q): p(p), q(q), v(q - p) {
        w = v.rotleft();
        m = v.mag2();
    }
    double mag2() const { return m; }
};


// quickhull
void convex_hull(vector<Point>& pts) {
    assert(!pts.empty());
    vector<int> pis(pts.size());
    iota(pis.begin(), pis.end(), 0);

    auto [ap, bp] = minmax_element(pis.begin(), pis.end(), [&](int a, int b) { return pts[a].x < pts[b].x || pts[a].x == pts[b].x && pts[a].y < pts[b].y; });
    int a = *ap, b = *bp;
    vector<double> cs(pts.size());
    vector<Point> res;

    function<void(int, int, vector<int>)> _seq;
    _seq = [&](int a, int b, vector<int> pis) {
        Point d = pts[b] - pts[a];
        int p = 0;
        for (int q = 0; q < pis.size(); q++) {
            int i = pis[q];
            cs[i] = (pts[i] - pts[a]).cross(d);
            if (cs[i] > 0) pis[p++] = i;
        }
        pis.erase(pis.begin() + p, pis.end());
        if (pis.empty()) {
            res.push_back(pts[a]);
        } else {
            int c = *max_element(pis.begin(), pis.end(), [&](int a, int b) { return cs[a] < cs[b]; });
            _seq(a, c, pis);
            _seq(c, b, pis);
        }
    };

    _seq(a, b, pis);
    _seq(b, a, pis);
    pts = res;
}


Point flip_on(const Seg& e, Point p) {
    return p - e.w * (2 * e.w.dot(p - e.p) / e.mag2());
}


Point pt_for(const Seg& e, double da, double db) {
    double bb = e.mag2();
    double X = (da*da - db*db - bb)/(2*bb);
    double T = sqrt(db*db/bb - X*X);
    return e.q + e.v * X + e.w * T;
}


vector<double> solve(int n, vector<double>& nirs, vector<double>& fars) {
    reverse(fars.begin(), fars.end());
    vector<double> sols = {fars.back()};
    fars.pop_back();
    if (!fars.empty()) {
        double nir = nirs.back(); nirs.pop_back();
        reverse(nirs.begin(), nirs.end());
        nirs.pop_back();
        fars.pop_back();
        vector<Seg> fixes = {{{0, 0}, {0, nir}}};
        for (int i = 0; i < nirs.size() || i < fars.size(); i++) {
            fixes.emplace_back(fixes.back().q, pt_for(fixes.back(), fars[i], nirs[i]));
        }

        vector<Point> pts = {fixes.back().q};
        reverse(fixes.begin(), fixes.end());
        for (const Seg& edge : fixes) {
            double ans = 0;
            for (const Point& p : pts) ans = max(ans, (edge.p - p).abs());
            sols.push_back(sols[0] + ans);
            for (int i = pts.size(); i--;) pts.push_back(flip_on(edge, pts[i]));
            convex_hull(pts);
        }
    }
    return sols;
}


int main() {
    int z;
    for (scanf("%d", &z); z--;) {
        int n;
        scanf("%d", &n);
        vector<double> nirs(n - 2), fars(n - 2);
        for (int i = 0; i < n - 2; i++) {
            scanf("%lf%lf", &nirs[i], &fars[i]);
        }
        for (double d : solve(n, nirs, fars)) {
            printf("%.16lf\n", d);
        }
    }
}
