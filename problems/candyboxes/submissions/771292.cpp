#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MAXN = 2e6+5;

int parent[MAXN], sz[MAXN];
int sumv[MAXN], bel[MAXN];

int findp(int x) {
  return parent[x] == x ? x : parent[x] = findp(parent[x]);
}

void unite(int a, int b) {
  a = findp(a);
  b = findp(b);
  if (a == b) return;
  if (sz[a] > sz[b]) swap(a, b);
  parent[a] = b;
  sz[b] += sz[a];
  sumv[b] += sumv[a];
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  int tot = n;
  rep(i, 1, n+1) {
    parent[i] = i;
    sz[i] = 1;
    sumv[i] = i;
    bel[i] = i;
  }
  while (m--) {
    int t;
    cin >> t;
    if (t == 1) {
      int p, q;
      cin >> p >> q;
      unite(bel[p], bel[q]);
    } else if (t == 2) {
      int p, q;
      cin >> p >> q;
      int rp = findp(bel[p]);
      int rq = findp(bel[q]);
      if (rp == rq) continue;
      sz[rp]--;
      sumv[rp] -= p;
      ++tot;
      parent[tot] = tot;
      sz[tot] = 1;
      sumv[tot] = p;
      bel[p] = tot;
      unite(tot, rq);
    } else {
      int p;
      cin >> p;
      int r = findp(bel[p]);
      cout << sz[r] << ' ' << sumv[r] << '\n';
    }
  }
}