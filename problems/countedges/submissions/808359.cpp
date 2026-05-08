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

const int MOD = 1e9+7;

struct mint {
  int v;
  mint(): v(0) {}
  mint(ll _v) { v = int((_v % MOD + MOD) % MOD); }
  explicit operator int() const { return v; }
};
mint operator+(mint a, mint b) { return mint((a.v + b.v) % MOD); }
mint operator-(mint a, mint b) { return mint((a.v - b.v + MOD) % MOD); }
mint operator*(mint a, mint b) { return mint((1ll*a.v*b.v) % MOD); }
mint& operator+=(mint &a, mint b) { a = a + b; return a; }
mint& operator-=(mint &a, mint b) { a = a - b; return a; }
mint& operator*=(mint &a, mint b) { a = a * b; return a; }

mint mpow(mint a, ll p) {
  mint r = 1;
  while (p) {
    if (p & 1) r = r * a;
    a = a * a;
    p >>= 1;
  }
  return r;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  const int MAXN = 105;
  static mint comb[MAXN][MAXN];
  for (int i = 0; i < MAXN; ++i) {
    comb[i][0] = comb[i][i] = mint(1);
    for (int j = 1; j < i; ++j) comb[i][j] = comb[i-1][j-1] + comb[i-1][j];
  }
  vector<mint> pow2;
  pow2.reserve(20000);
  pow2.pb(mint(1));
  for (int i = 1; i < 20000; ++i) pow2.pb(pow2.back() * mint(2));
  int TC;
  cin >> TC;
  while (TC--) {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
      int x, y;
      cin >> x >> y;
      x--; y--;
      adj[x].pb(y);
      if (x != y) adj[y].pb(x);
    }
    const int INF = 1e9;
    vector<array<int, 2>> dist(N, {INF, INF});
    queue<pair<int, int>> q;
    auto pushst = [&](int node, int d) {
      int p = d & 1;
      if (dist[node][p] != INF) return;
      dist[node][p] = d;
      q.push({node, d});
    };
    pushst(0, 0);
    while (!q.empty()) {
      auto [u, d] = q.front();
      q.pop();
      for (int v : adj[u]) {
        if (dist[v][(d+1)&1] == INF) {
          dist[v][(d+1)&1] = d+1;
          q.push({v, d+1});
        }
      }
    }
    for (int i = 0; i < N; ++i) if (dist[i][0] > dist[i][1]) swap(dist[i][0], dist[i][1]);
    //bipartite graph
    if (dist[0][1] == INF) {
      vector<int> cnt(N, 0);
      for (int i = 0; i < N; ++i) {
        int d = dist[i][0];
        if (d < INF) ++cnt[d];
      }
      mint ans = 1;
      for (int level = 1; level < N; ++level) {
        if (cnt[level] == 0) continue;
        mint base = pow2[cnt[level-1]] - mint(1);
        ans *= mpow(base, cnt[level]);
      }
      cout << (int)ans << '\n';
      continue;
    }
    int LIM = 4 * N;
    vector<vector<int>> S(LIM, vector<int>(LIM, 0));
    int maxsum = 0;
    for (int i = 0; i < N; ++i) {
      int a = dist[i][0], b = dist[i][1];
      if (a > b) swap(a, b);
      if (a == INF) a = LIM-1;
      if (b == INF) b = LIM-1;
      S[a][b]++;
      mxto(maxsum, a+b);
    }
    mint ans = 1;
    for (int sum = 1; sum <= maxsum; sum += 2) {
      int s0 = S[0][sum];
      vector<mint> dp(s0 + 1);
      dp[s0] = mint(1);
      for (int a = 1; a <= sum/2; ++a) {
        int b = sum-a;
        if (a >= LIM || b >= LIM) continue;
        int num = S[a][b];
        vector<mint> dp_int(num+1);
        int prev_num = (a >= 1 && b+1 < LIM) ? S[a-1][b+1] : 0;
        for (int x = 0; x <= num; ++x) {
          mint ways_x = mint(0);
          for (int y = 0; y <= prev_num; ++y) {
            mint tot_mul = mint();
            for (int k = 0; k <= y; ++k) {
              mint term = comb[y][k] * mpow(pow2[prev_num-k] - mint(1), (num - x));
              if (k & 1) tot_mul -= term;
              else tot_mul += term;
            }
            ways_x += tot_mul * dp[y];
          }
          dp_int[x] = ways_x * comb[num][x];
        }
        int lower_num = (a >= 1 && b >= 1 && b-1 < LIM) ? S[a-1][b-1] : 0;
        vector<mint> ndp(num+1);
        for (int x = 0; x <= num; ++x) for (int y = 0; y <= num; ++y) {
          if (x + y > num) break;
          mint choose_nodes = comb[num-y][x];
          mint mul = mpow(pow2[lower_num] - mint(1), (num - x));
          ndp[x] += mul * dp_int[y] * choose_nodes;
        }
        dp.swap(ndp);
      }
      int a_final = sum / 2, b_final = a_final + 1, num_final = 0;
      if (a_final < LIM && b_final < LIM) num_final = S[a_final][b_final];
      mint ans_for_layer = 0;
      for (int y = 0; y <= num_final; ++y) {
        mint tot_mul = 0;
        for (int k = 0; k <= y; ++k) {
          int rem = num_final - k;
          ll pairs = 1ll * rem * (rem + 1) / 2;
          mint term = comb[y][k] * pow2[pairs];
          if (k & 1) tot_mul -= term;
          else tot_mul += term;
        }
        ans_for_layer += tot_mul * dp[y];
      }
      ans *= ans_for_layer;
    }
    cout << (int)ans << '\n';
  }
}