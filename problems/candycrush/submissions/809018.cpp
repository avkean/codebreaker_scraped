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

const ll NEG = LLONG_MIN / 4;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, C_input;
  ll P;
  cin >> N >> C_input >> P;
  int C = C_input;
  vector<string> g(N+1);
  for (int i = 1; i <= N; ++i) {
    string s;
    cin >> s;
    g[i] = " " + s;
  }
  vector<vector<int>> run_start(N+1, vector<int>(N+1));
  vector<vector<int>> run_end(N+1, vector<int>(N+1));
  for (int i = 1; i <= N; ++i) {
    int j = 1;
    while (j <= N) {
      int k = j;
      while (k+1 <= N && g[i][k+1] == g[i][j]) k++;
      for (int t = j; t <= k; ++t) {
        run_start[i][t] = j;
        run_end[i][t] = k;
      }
      j = k+1;
    }
  }
  vector<int> Vlen(N+1, 0);
  for (int col = 1; col <= N; ++col) {
    int r = 1;
    while (r <= N) {
      int s = r;
      while (r+1 <= N && g[r+1][col] == g[s][col]) ++r;
      int len = r - s + 1;
      mxto(Vlen[col], len);
      ++r;
    }
  }
  vector<vector<int>> Hmaxlen(N+2, vector<int>(N+2, 0));
  for (int row = 1; row <= N; ++row) {
    vector<int> len_ending(N+1, 0);
    for (int j = 1; j <= N; ++j) len_ending[j] = j - run_start[row][j] + 1;
    for (int l = 1; l <= N; ++l) {
      int best = 0;
      for (int r = l; r <= N; ++r) {
        int cur = min(len_ending[r], r - l + 1);
        mxto(best, cur);
        mxto(Hmaxlen[l][r], best);
      }
    }
  }
  int LOG = 1;
  while ((1 << LOG) <= N) ++LOG;
  vector<vector<int>> st(LOG, vector<int>(N+1, 0));
  for (int i = 1; i <= N; ++i) st[0][i] = Vlen[i];
  for (int k = 1; k < LOG; ++k) {
    for (int i = 1; i + (1 << k) - 1 <= N; ++i) {
      st[k][i] = max(st[k-1][i], st[k-1][i + (1<<(k-1))]);
    }
  }
  auto rmqV = [&](int l, int r) -> int {
    if (l > r) return 0;
    int len = r - l + 1;
    int k = 31 - __builtin_clz(len);
    return max(st[k][l], st[k][r - (1<<k) + 1]);
  };
  vector<vector<int>> H_touch_left(N+2, vector<int>(N+2, 0));
  vector<vector<int>> H_touch_right(N+2, vector<int>(N+2, 0));
  vector<vector<char>> H_touch_both(N+2, vector<char>(N+2, 0));
  for (int row = 1; row <= N; ++row) {
    for (int l = 1; l <= N; ++l) {
      int e = run_end[row][l];
      if (e < l) continue;
      for (int r = l; r <= N; ++r) {
        int len = min(e, r) - l + 1;
        mxto(H_touch_left[l][r], len);
      }
    }
    for (int r = 1; r <= N; ++r) {
      int s = run_start[row][r];
      if (s > r) continue;
      for (int l = 1; l <= r; ++l) {
        int len = r - max(s, l) + 1;
        mxto(H_touch_right[l][r], len);
      }
    }
    int j = 1;
    while (j <= N) {
      int k = j;
      while (k+1 <= N && g[row][k+1] == g[row][j]) ++k;
      for (int l = j; l <= k; ++l) {
        for (int r = l; r <= k; ++r) {
          H_touch_both[l][r] = 1;
        }
      }
      j = k+1;
    }
  }
  auto sq = [&](int x) -> ll { return 1ll * x * x; };
  vector<vector<ll>> S_any(N+2, vector<ll>(N+2, 0)), S_none(N+2, vector<ll>(N+2, 0)), S_left(N+2, vector<ll>(N+2, 0)), S_right(N+2, vector<ll>(N+2, 0)), S_both(N+2, vector<ll>(N+2, 0));
  for (int l = 1; l <= N; ++l) {
    for (int r = l; r <= N; ++r) {
      int len_h = Hmaxlen[l][r];
      int len_v = rmqV(l, r);
      int any_len = max(len_h, len_v);
      if (any_len >= 3) S_any[l][r] = sq(any_len);
      if (l+1 <= r-1) {
        int len_h_in = Hmaxlen[l+1][r-1];
        int len_v_in = rmqV(l+1, r-1);
        int none_len = max(len_h_in, len_v_in);
        if (none_len >= 3) S_none[l][r] = sq(none_len);
      } else S_none[l][r] = 0;
      int best_left = H_touch_left[l][r];
      mxto(best_left, Vlen[l]);
      if (best_left >= 3) S_left[l][r] = sq(best_left);
      int best_right = H_touch_right[l][r];
      mxto(best_right, Vlen[r]);
      if (best_right >= 3) S_right[l][r] = sq(best_right);
      int best_both = 0;
      if (l == r) best_both = max(Vlen[l], Hmaxlen[l][r]);
      else if (H_touch_both[l][r]) best_both = (r - l + 1);
      if (best_both >= 3) S_both[l][r] = sq(best_both);
    }
  }
  int K_max = (int)min<ll>(P, N);
  vector<vector<ll>> prev(N+2, vector<ll>(N+2, NEG));
  prev[C][C] = 0;
  ll ans = 0;
  for (int t = 0; t <= K_max; ++t) {
    for (int l = 1; l <= N; ++l) for (int r = l; r <= N; ++r) {
      if (prev[l][r] == NEG) continue;
      ll base = prev[l][r];
      ll s_any = S_any[l][r];
      ll remain = P - t;
      if (remain < 0) continue;
      ll total = base;
      if (s_any > 0 && remain > 0) total += remain * s_any;
      mxto(ans, total);
    }
    if (t == K_max) break;
    vector<vector<ll>> nxt(N+2, vector<ll>(N+2, NEG));
    for (int l = 1; l <= N; ++l) for (int r = l; r <= N; ++r) {
      if (prev[l][r] == NEG) continue;
      ll cur = prev[l][r];
      if (S_none[l][r] > 0) mxto(nxt[l][r], cur + S_none[l][r]);
      if (l > 1 && S_left[l][r] > 0) mxto(nxt[l-1][r], cur + S_left[l][r]);
      if (r < N && S_right[l][r] > 0) mxto(nxt[l][r+1], cur + S_right[l][r]);
      if (l > 1 && r < N && S_both[l][r] > 0) mxto(nxt[l-1][r+1], cur + S_both[l][r]);
    }
    prev.swap(nxt);
  }
  cout << ans;
}