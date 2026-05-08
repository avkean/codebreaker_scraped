#include <bits/stdc++.h>
using namespace std;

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

const ll NEG = (ll)(-9e18);

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int K, n, m;
  ll A, B;
  cin >> K >> n >> m >> A >> B;
  vector<ll> V(K+1);
  for (int i = 1; i <= K; ++i) cin >> V[i];
  vector<int> S(n+1), T(m+1);
  for (int i = 1; i <= n; ++i) cin >> S[i];
  for (int i = 1; i <= m; ++i) cin >> T[i];
  vector<ll> val0(m+1, NEG);
  val0[0] = 0;
  for (int i = 1; i <= m; ++i) val0[i] = A + (ll)i * B;
  vector<ll> M_prev(m+1, NEG), GS_prev(m+1, NEG), GT_prev(m+1, NEG);
  vector<ll> M_cur(m+1, NEG), GS_cur(m+1, NEG), GT_cur(m+1, NEG);
  ll ans = val0[m];
  for (int i = 1; i <= n; ++i) {
    for (int j = 0; j <= m; ++j) mxto(M_prev[j], val0[j]);
    fill(M_cur.begin(), M_cur.end(), NEG);
    fill(GS_cur.begin(), GS_cur.end(), NEG);
    fill(GT_cur.begin(), GT_cur.end(), NEG);
    GS_cur[0] = NEG;
    if (GS_prev[0] != NEG) mxto(GS_cur[0], GS_prev[0] + B);
    if (M_prev[0] != NEG) mxto(GS_cur[0], M_prev[0] + A + B);
    if (GT_prev[0] != NEG) mxto(GS_cur[0], GT_prev[0] + A + B);
    M_cur[0] = NEG;
    GT_cur[0] = NEG;
    for (int j = 1; j <= m; ++j) {
      ll cand_gs = NEG;
      if (GS_prev[j] != NEG) mxto(cand_gs, GS_prev[j] + B);
      if (M_prev[j] != NEG) mxto(cand_gs, M_prev[j] + A + B);
      if (GT_prev[j] != NEG) mxto(cand_gs, GT_prev[j] + A + B);
      GS_cur[j] = cand_gs;
      ll cand_m = NEG;
      if (S[i] == T[j]) {
        ll prevBest = NEG;
        if (M_prev[j-1] != NEG) mxto(prevBest, M_prev[j-1]);
        if (GS_prev[j-1] != NEG) mxto(prevBest, GS_prev[j-1]);
        if (GT_prev[j-1] != NEG) mxto(prevBest, GT_prev[j-1]);
        if (prevBest != NEG) cand_m = prevBest + V[T[j]];
      }
      M_cur[j] = cand_m;
      ll cand_gt = NEG;
      if (GT_cur[j-1] != NEG) mxto(cand_gt, GT_cur[j-1] + B);
      if (M_cur[j-1] != NEG) mxto(cand_gt, M_cur[j-1] + A + B);
      if (GS_cur[j-1] != NEG) mxto(cand_gt, GS_cur[j-1] + A + B);
      GT_cur[j] = cand_gt;
    }
    ll best_at_i = NEG;
    mxto(best_at_i, M_cur[m]);
    mxto(best_at_i, GS_cur[m]);
    mxto(best_at_i, GT_cur[m]);
    if (best_at_i != NEG) mxto(ans, best_at_i);
    M_prev.swap(M_cur);
    GS_prev.swap(GS_cur);
    GT_prev.swap(GT_cur);
  }
  cout << ans;
}