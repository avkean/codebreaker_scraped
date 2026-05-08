#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

class DSU {
public:
  DSU(int n) {
    parent.resize(n);
    rank.resize(n, 0);
    for (int i = 0; i < n; ++i) parent[i] = i;
  }
  int find(int u) {
    if (parent[u] != u) parent[u] = find(parent[u]);
    return parent[u];
  }
  bool unite(int u, int v) {
    int ru = find(u), rv = find(v);
    if (ru != rv) {
      if (rank[ru] < rank[rv]) swap(ru, rv);
      parent[rv] = ru;
      if (rank[ru] == rank[rv]) rank[ru]++;
      return 1;
    }
    return 0;
  }
private:
  vector<int> parent, rank;
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vector<tuple<int, int, int>> edges;
  vector<pair<int, int>> towns(N);
  for (int i = 0; i < N; ++i) cin >> towns[i].fr >> towns[i].sc;
  vector<tuple<int, int, int>> x_sorted;
  for (int i = 0; i < N; ++i) x_sorted.pb({towns[i].fr, towns[i].sc, i});
  sort(x_sorted.begin(), x_sorted.end());
  for (int i = 1; i < N; ++i) {
    int cost = min(abs(get<0>(x_sorted[i])-get<0>(x_sorted[i-1])), abs(get<1>(x_sorted[i])-get<1>(x_sorted[i-1])));
    edges.pb({cost, get<2>(x_sorted[i-1]), get<2>(x_sorted[i])});
  }
  vector<tuple<int, int, int>> y_sorted;
  for (int i = 0; i < N; ++i) y_sorted.pb({towns[i].sc, towns[i].fr, i});
  sort(y_sorted.begin(), y_sorted.end());
  for (int i = 1; i < N; ++i) {
    int cost = min(abs(get<0>(y_sorted[i])-get<0>(y_sorted[i-1])), abs(get<1>(y_sorted[i])-get<1>(y_sorted[i-1])));
    edges.pb({cost, get<2>(y_sorted[i-1]), get<2>(y_sorted[i])});
  }
  sort(edges.begin(), edges.end());
  DSU dsu(N);
  int ans = 0;
  for (const auto &[cost, u, v] : edges) {
    if (dsu.unite(u, v)) ans += cost;
  }
  cout << ans;
}