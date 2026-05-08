#include <bits/stdc++.h>
 
class segment_tree {
  constexpr static int enlarge(int n) {
    int res = 1;
    while (res < n) {
      res <<= 1;
    }
    return res;
  }
 
protected:
  const int n, en;
 
  int q;
  std::function<long long(int, int)> calc;
  std::vector<long long> ans;
  std::vector<std::vector<std::pair<int, int>>> Q;
 
  void insert(int u, int l, int r, int L, int R, int x, int id) {
    if (L <= l && r <= R) {
      Q[u].emplace_back(x, id);
      return;
    }
    int mid = (l + r) >> 1;
    if (L < mid) {
      insert(u << 1, l, mid, L, R, x, id);
    }
    if (mid < R) {
      insert(u << 1 | 1, mid, r, L, R, x, id);
    }
  }
 
  std::vector<int> reduce(std::vector<int> X, std::vector<int> Y) {
    std::list<int> c(Y.begin(), Y.end());
    auto x = X.begin();
    auto y = c.begin();
    auto cnt = Y.size();
    while (cnt > X.size()) {
      if (calc(*x, *y) < calc(*x, *std::next(y))) {
        y = c.erase(y);
        --cnt;
        if (y != c.begin()) {
          --x, --y;
        }
      } else if (std::next(x) == X.end()) {
        c.erase(std::next(y));
        --cnt;
      } else {
        ++x, ++y;
      }
    }
    return std::vector<int>(c.begin(), c.end());
  }
 
  void get_pos(std::vector<int> X, std::vector<int> Y, 
               int d, std::vector<int> &pos) {
    if (X.empty()) {
      return;
    }
    Y = reduce(X, Y);
    if ((int)X.size() == 1) {
      pos[0] = Y[0];
      return;
    }
    std::vector<int> r;
    for (int i = 0; i < (int)X.size(); i += 2) {
      r.push_back(X[i]);
    }
    get_pos(r, Y, d + 1, pos);
    int p = 0;
    for (int i = 1; i < (int)X.size(); i += 2) {
      while (Y[p] < pos[(i - 1) << d]) {
        ++p;
      }
      int l = p, r;
      if (i + 1 == (int)X.size()) {
        r = (int)Y.size() - 1;
      } else {
        while (Y[p] < pos[(i + 1) << d]) {
          ++p;
        }
        r = p;
      }
      pos[i << d] = Y[l];
      long long max = calc(X[i], Y[l]);
      for (int j = l + 1; j <= r; ++j) {
        long long t = calc(X[i], Y[j]);
        if (t > max) {
          pos[i << d] = Y[j];
          max = t;
        }
      }
    }
  }
 
  void query(int u, int l, int r) {
    std::vector<int> Y;
    for (int i = l; i < r; ++i) {
      Y.push_back(i);
    }
    std::vector<int> X;
    for (auto p : Q[u]) {
      X.push_back(p.first);
    }
    std::vector<int> pos(X.size());
    get_pos(X, Y, 0, pos);
    for (int i = 0; i < (int)Q[u].size(); ++i) {
      int id = Q[u][i].second;
      ans[id] = std::max(ans[id], calc(Q[u][i].first, pos[i]));
    }
    if (l + 1 == r) {
      return;
    }
    int mid = (l + r) >> 1;
    query(u << 1, l, mid);
    query(u << 1 | 1, mid, r);
  }
 
public:
  segment_tree(int t_n, int t_q, std::function<long long(int, int)> t_c)
  : n(t_n), en(enlarge(n)), q(t_q), calc(t_c), ans(q), Q(en << 1) {}
 
  void insert(int l, int r, int x, int id) {
    if (l < r) {
      insert(1, 0, n, l, r, x, id);
    }
  }
 
  std::vector<long long> query() {
    query(1, 0, n);
    return ans;
  }
};
 
int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
 
  int n;
  long long m;
  std::cin >> n >> m;
  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }
  int q;
  std::cin >> q;
  std::vector<std::vector<std::pair<int, int>>> Qr(n + 1), Ql(n + 1);
  for (int i = 0; i < q; ++i) {
    int l, r;
    std::cin >> l >> r;
    --l;
    int x = (l + r) >> 1;
    Qr[r].emplace_back(x, i);
    Ql[n - l].emplace_back(n - x, i);
  }
 
  std::vector<long long> ans(q);
 
  auto solve = [&](const std::vector<std::vector<std::pair<int, int>>> &Q) {
    std::vector<long long> sum(n + 1), sumi(n + 1);
    for (int i = 0; i < n; ++i) {
      sum[i + 1] = sum[i] + a[i];
    }
    for (int i = 0; i < n; ++i) {
      sumi[i + 1] = sumi[i] + a[i] * i;
    }
 
    auto calc_sum = [&](int l, int r) {
      return sum[std::min(r, n)] - sum[std::max(l, 0)];
    };
 
    std::vector<int> len(n);
    for (int i = 0; i < n; ++i) {
      if (i) {
        len[i] = std::max(0, len[i - 1] - 1);
      }
      while ((i - len[i] >= 0 || i + len[i] < n) && 
             calc_sum(i - len[i], i + len[i] + 1) < m) {
        ++len[i];
      }
    }
 
    auto calc = [&](int x, int r) -> long long {
      if (x >= r) {
        return 0;
      }
      int l = std::max(0, x - (r - x) + 1);
      return (2 * sum[x] - sum[l] - sum[r]) * x -
             (2 * sumi[x] - sumi[l] - sumi[r]) +
             (m - sum[r] + sum[l]) * (r - x);
    };
 
    auto g = [&](int r, int x) {
      return calc(x, std::min(r, x + len[x]));
    };
 
    segment_tree T(n, q, g);
    for (int r = 1; r <= n; ++r) {
      for (auto p : Q[r]) {
        T.insert(p.first, r, r, p.second);
      }
    }
    auto tmp = T.query();
    for (int i = 0; i < q; ++i) {
      ans[i] = std::max(ans[i], tmp[i]);
    }
  };
 
  solve(Qr);
  std::reverse(a.begin(), a.end());
  solve(Ql);
  for (int i = 0; i < q; ++i) {
    std::cout << ans[i] << "\n";
  }
}
