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

struct Query { int l, r, idx; };

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  vc<int> x(n);
  rep(i, 0, n) cin >> x[i];
  vc<int> dv = x;
  sort(all(dv));
  dv.erase(unique(all(dv)), dv.end());
  vc<int> comp(n);
  rep(i, 0, n) comp[i] = lower_bound(all(dv), x[i]) - dv.begin() + 1;
  int BLOCK = sqrt(n)+1;
  vv<int> qbl((n+BLOCK-1)/BLOCK);
  vc<int> l(q), r(q), ans(q);
  rep(i, 0, q) {
    cin >> l[i] >> r[i];
    l[i]--;
    r[i]--;
    qbl[l[i]/BLOCK].pb(i);
  }
  vc<int> freq(n+5);
  for (int blk = 0; blk < (n+BLOCK-1)/BLOCK; ++blk) {
    if (!sz(qbl[blk])) continue;
    sort(all(qbl[blk]), [&](int a, int b) { return r[a] < r[b]; });
    fill(all(freq), 0);
    int cr = (blk+1) * BLOCK - 1, mi = 0;
    for (int idx : qbl[blk]) {
      while (cr < r[idx]) {
        cr++;
        freq[comp[cr]]++;
        mxto(mi, freq[comp[cr]] * x[cr]);
      }
      int res = mi, le = min(r[idx], (blk+1) * BLOCK - 1);
      for (int j = l[idx]; j <= le; ++j) {
        freq[comp[j]]++;
        mxto(res, freq[comp[j]] * x[j]);
      }
      for (int j = l[idx]; j <= le; ++j) freq[comp[j]]--;
      ans[idx] = res;
    }
  }
  rep(i, 0, q) cout << ans[i] << '\n';
}