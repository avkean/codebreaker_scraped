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

const int MOD = 1e9+7;
const int MX = 1e5+5;

int N, K;
vector<int> adj[MX];
bool bad = 0;

bool ok(const vector<int>& V, int mid) {
  int l = 0, r = V.size()-1;
  for (int i = 0; i < V.size()/2; ++i) {
    if (l == mid) l++;
    if (r == mid) r--;
    if (V[l] + V[r] < K) return 0;
    l++; r--;
  }
  return 1;
}

int dfs(int x, int y) {
  if (bad) return -1;
  vector<int> v;
  for (auto t : adj[x]) if (t != y) {
    int d = dfs(t, x) + 1; if (bad) return -1;
    v.pb(min(K, d));
  }
  sort(v.begin(), v.end());
  bool al = 1;
  int mx = -MOD;
  {
    auto V = v;
    if (V.size() & 1) V.insert(V.begin(), 0);
    al = ok(V, -1);
  }
  {
    auto V = v;
    if (!(V.size() & 1)) V.insert(V.begin(), 0);
    int lo = -1, hi = V.size() - 1;
    while (lo < hi) {
      int mid = (lo + hi + 1) / 2;
      if (ok(V, mid)) lo = mid;
      else hi = mid-1;
    }
    if (lo >= 0) mx = V[lo];
  }
  if (x == 1) {
    if (!al) bad = 1;
    return -1;
  }
  if (mx != -MOD) return mx;
  if (al) return 0;
  bad = 1;
  return -1;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N;
  for (int i = 1; i < N; ++i) {
    int a, b;
    cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  int lo = 1, hi = N-1;
  while (lo < hi) {
    int mid = (lo + hi + 1) / 2;
    K = mid;
    bad = 0;
    dfs(1, 0);
    if (bad) hi = mid-1;
    else lo = mid;
  }
  cout << lo;
}