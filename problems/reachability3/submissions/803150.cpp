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

const int MAXN = 5010;

int n;
vector<int> reach;
vector<vector<pair<int, int>>> adj;
vector<vector<bitset<MAXN>>> dpstates;
vector<vector<pair<int, int>>> decisionstack;
vector<int> visited, remaining;
vector<pair<int, int>> parentedge;
vector<int> answer;

inline void trim(bitset<MAXN> &b, int R) {
  for (int i = R + 1; i < MAXN; ++i) b.reset(i);
}

bitset<MAXN> conv(bitset<MAXN> a, bitset<MAXN> b, int R) {
  if (a.count() < b.count()) swap(a, b);
  bitset<MAXN> res;
  res.reset();
  for (int i = 0; i <= R; ++i) {
    if (b.test(i)) res |= (a << i);
  }
  trim(res, R);
  return res;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> n;
  reach.resize(n);
  for (int i = 0; i < n; ++i) cin >> reach[i];
  adj.assign(n, {});
  for (int i = 0; i < n-1; ++i) {
    int u, v;
    cin >> u >> v;
    --u; --v;
    adj[u].pb({v, i});
    adj[v].pb({u, ~i});
  }
  dpstates.assign(n, {});
  decisionstack.assign(n, {});
  visited.assign(n, 0);
  parentedge.assign(n, {-1, 0});
  remaining.assign(n, 0);
  answer.assign(n-1, 0);
  for (int i = 0; i < n; ++i) {
    bitset<MAXN> b;
    b.reset();
    b.set(1);
    dpstates[i].pb(b);
    decisionstack[i].pb({0, 0});
  }
  vector<vector<int>> nodesbyreach(n+1);
  for (int i = 0; i < n; ++i) nodesbyreach[reach[i]].pb(i);
  auto setEdge = [&](int e, int v) {
    if (e >= 0) answer[e] = v;
    else {
      if (v == 2) v = 3;
      else if (v == 3) v = 2;
      answer[~e] = v;
    }
  };
  for (int R = 1; R <= n; ++R) {
    for (int s : nodesbyreach[R]) {
      if (visited[s]) continue;
      vector<int> comp;
      queue<int> q;
      q.push(s);
      visited[s] = 1;
      while (!q.empty()) {
        int x = q.front();
        q.pop();
        comp.pb(x);
        for (auto [y, e] : adj[x]) {
          if (reach[y] < reach[x]) {
            bitset<MAXN> cur = dpstates[x].back();
            bitset<MAXN> nxt = cur | (cur << reach[y]);
            trim(nxt, R);
            dpstates[x].pb(nxt);
            decisionstack[x].pb({e, y});
          } else if (reach[y] == reach[x] && !visited[y]) {
            visited[y] = 1;
            parentedge[y] = {x, e};
            q.push(y);
          }
        }
      }
      for (int i = (int)comp.size() - 1; i > 0; --i) {
        int y = comp[i];
        auto [x, e] = parentedge[y];
        if (dpstates[y].back().test(R)) dpstates[y].back().set(0);
        bitset<MAXN> merged = conv(dpstates[x].back(), dpstates[y].back(), R);
        dpstates[x].pb(merged);
        decisionstack[x].pb({~e, y});
      }
      if (!dpstates[s].back().test(R)) {
        cout << "NO";
        return 0;
      }
      remaining[s] = R;
      for (int x : comp) {
        for (int i = (int)dpstates[x].size() - 1; i > 0; --i) {
          auto [e, y] = decisionstack[x][i];
          if (reach[y] < reach[x]) {
            if (dpstates[x][i-1].test(remaining[x])) {
              setEdge(e, 4);
            } else {
              setEdge(e, 2);
              remaining[x] -= reach[y];
            }
          } else {
            bool ok = 0;
            for (int k = 0; k <= remaining[x]; ++k) {
              if (dpstates[x][i-1].test(k) && dpstates[y].back().test(remaining[x] - k)) {
                remaining[y] = remaining[x] - k;
                remaining[x] = k;
                if (remaining[y] == 0) {
                  remaining[y] = R;
                  setEdge(e, 4);
                } else {
                  setEdge(e, 1);
                }
                ok = 1;
                break;
              }
            }
            if (!ok) {
              cout << "NO";
              return 0;
            }
          }
        }
        if (remaining[x] != 1) {
          cout << "NO";
          return 0;
        }
      }
    }
  }
  cout << "YES\n";
  for (int x : answer) cout << x;
}