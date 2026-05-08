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

const ll LIM = (ll)4e18;

int M, K;
ll R;
string S;
ll dp[50005][4][11];
bool vis[50005][4][11];

ll solve(int pos, int last, int seg) {
  if (seg > K) return 0;
  if (pos == M) return 1;
  ll &res = dp[pos][last][seg];
  if (vis[pos][last][seg]) return res;
  vis[pos][last][seg] = 1;
  res = 0;
  for (int x = 0; x < 4; ++x) {
    char c = "ACGT"[x];
    if (S[pos] != 'N' && S[pos] != c) continue;
    int nseg = seg;
    if (pos > 0 && x < last) nseg++;
    res += solve(pos+1, x, nseg);
    if (res > LIM) res = LIM;
  }
  return res;
}

string build(int pos, int last, int seg, ll R) {
  if (pos == M) return "";
  for (int x = 0; x < 4; ++x) {
    char c = "ACGT"[x];
    if (S[pos] != 'N' && S[pos] != c) continue;
    int nseg = seg;
    if (pos > 0 && x < last) nseg++;
    ll cnt = solve(pos+1, x, nseg);
    if (cnt >= R) return string(1, c) + build(pos+1, x, nseg, R);
    R -= cnt;
  }
  return "";
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> M >> K >> R;
  cin >> S;
  setval(vis, 0);
  cout << build(0, 0, 1, R);
}