#include <bits/stdc++.h>
using namespace std;

void Main() {
  int N;
  cin >> N;

  vector<int> A(N), B(N);
  for (int i = 2; i < N; i++) {
    cin >> A[i] >> B[i];
  }

  using point = array<double, 2>;

  vector<point> pts(N);
  vector<double> ans(N);

  pts[1] = {0, 1.0 * A[2]};
  pts[2] = {0, 0};

  const auto Distance = [&](point a, point b) {
    return sqrt((a[0] - b[0]) * (a[0] - b[0]) +
                (a[1] - b[1]) * (a[1] - b[1]));
  };

  const auto Dot = [&](point a, point b, point c) {
    return (1.0 * (b[0] - a[0]) * (c[0] - a[0]) +
            1.0 * (b[1] - a[1]) * (c[1] - a[1]));
  };

  const auto Cross = [&](point a, point b, point c) {
    return (1.0 * (b[0] - a[0]) * (c[1] - a[1]) -
            1.0 * (b[1] - a[1]) * (c[0] - a[0]));
  };

  // Configuration always possible and non-degenerate, since 2 * 1234 > 2345
  // Maintain convex hull of "origin", with the last vector as frame of reference

  const auto Merge = [&](vector<point> hull1, vector<point> hull2) {
    vector<point> pts;
    for (auto p : hull1) pts.emplace_back(p);
    for (auto p : hull2) pts.emplace_back(p);
    sort(begin(pts), end(pts));
    pts.resize(unique(begin(pts), end(pts)) - begin(pts));
    if (pts.size() <= 2) return pts;
    vector<point> hull;
    for (int rep = 0; rep < 2; rep++) {
      for (auto p : pts) {
        while (hull.size() >= 2 && Cross(end(hull)[-2], end(hull)[-1], p) < 0) {
          hull.pop_back();
        }
        hull.push_back(p);
      }
      reverse(begin(pts), end(pts));
    }
    hull.resize(unique(begin(hull), end(hull)) - begin(hull));
    assert(hull.front() == hull.back());
    hull.pop_back();
    return hull;
  };

  vector<point> hull;
  hull.push_back({0, 0});

  for (int n = 3; n < N; n++) {
    double AB = A[n - 1];
    double AC = B[n];
    double BC = A[n];
    double cosA = (AB * AB + AC * AC - BC * BC) / (2 * AC * AB);
    double sinA = sin(acos(cosA));

    point unit;
    unit[0] = 1.0 * (pts[n - 1][0] - pts[n - 2][0]) / AB;
    unit[1] = 1.0 * (pts[n - 1][1] - pts[n - 2][1]) / AB;

    point v1 = {-unit[1], unit[0]};
    point v2 = {unit[1], -unit[0]};

    point C = pts[n - 2];
    C[0] += AC * cosA * unit[0] + AC * sinA * v1[0];
    C[1] += AC * cosA * unit[1] + AC * sinA * v1[1];
    pts[n] = C;

    point C2 = pts[n - 2];
    C2[0] += AC * cosA * unit[0] + AC * sinA * v2[0];
    C2[1] += AC * cosA * unit[1] + AC * sinA * v2[1];

    point p = pts[n - 1];
    double cosB = Dot(p, C2, C) / (Distance(p, C) * Distance(p, C2));
    double sinB = Cross(p, C2, C) / (Distance(p, C) * Distance(p, C2));

    vector<point> hull2;
    for (auto [x, y] : hull) {
      hull2.push_back({(x - p[0]) * cosB - (y - p[1]) * sinB + p[0],
                       (x - p[0]) * sinB + (y - p[1]) * cosB + p[1]});
    }

    hull = Merge(hull, hull2);
    for (auto start : hull) {
      ans[n] = max(ans[n], Distance(start, pts[n]));
    }
  }

  for (int i = 2; i < N; i++) {
    cout << fixed << setprecision(12) << ans[i] + B[2] << '\n';
  }
}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  int T;
  cin >> T;
  while (T--) {
    Main();
  }
  return 0;
}
