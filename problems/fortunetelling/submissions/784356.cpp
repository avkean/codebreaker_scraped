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

struct ST {
  int n; vector<int> t;
  ST(int _n = 0) { init(_n); }
  void init(int _n) { n = 1; while (n < _n) n <<= 1; t.assign(2*n, 0); }
  void build(const vector<int> &a) {
    int m = (int)a.size(); init(m);
    for (int i = 0; i < m; ++i) t[n+i] = a[i];
    for (int i = n-1; i > 0; --i) t[i] = max(t[i<<1], t[i<<1|1]);
  }
  int query(int l, int r) {
    if (l > r) return 0;
    l += n; r += n; int res = 0;
    while (l <= r) {
      if (l & 1) mxto(res, t[l++]);
      if (!(r & 1)) mxto(res, t[r--]);
      l >>= 1; r >>= 1;
    }
    return res;
  }
};

struct Fenwick {
  int n; vector<int> f;
  Fenwick(int _n = 0) { init(_n); }
  void init(int _n) { n = _n; f.assign(n+1, 0); }
  void add(int i, int v) { for (; i <= n; i += i & -i) f[i] += v; }
  int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += f[i]; return s; }
  int range_sum(int l, int r) { if (l > r) return 0; return sum(r) - sum(l-1); }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, K; cin >> N >> K;
  vector<ll> A(N), B(N);
  for (int i = 0; i < N; ++i) cin >> A[i] >> B[i];
  vector<ll> T(K+1);
  vector<pair<ll, int>> Tpos; Tpos.reserve(K);
  for (int j = 1; j <= K; ++j) { cin >> T[j]; Tpos.emplace_back(T[j], j); }
  sort(Tpos.begin(), Tpos.end(), [](const pair<ll, int> &x, const pair<ll, int> &y) { if (x.fr != y.fr) return x.fr > y.fr; return x.sc < y.sc; });
  vector<ll> uniq; uniq.reserve(K);
  for (int j = 1; j <= K; ++j) uniq.pb(T[j]);
  sort(uniq.begin(), uniq.end()); uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());
  int M = (int)uniq.size();
  vector<int> lastpos(M, 0);
  for (int j = 1; j <= K; ++j) {
    int idx = lower_bound(uniq.begin(), uniq.end(), T[j]) - uniq.begin();
    lastpos[idx] = j;
  }
  ST seg; seg.build(lastpos);
  struct Card { ll lo, hi; bool init_lo; int pos; };
  vector<Card> cards; cards.reserve(N);
  for (int i = 0; i < N; ++i) {
    ll a = A[i], b = B[i];
    if (a <= b) {
      ll lo = a, hi = b; bool init_lo = 1;
      cards.pb({lo, hi, init_lo, 0});
    } else {
      ll lo = b, hi = a; bool init_lo = 0;
      cards.pb({lo, hi, init_lo, 0});
    }
  }
  for (int i = 0; i < N; ++i) {
    ll lo = cards[i].lo, hi = cards[i].hi;
    if (lo >= hi) { cards[i].pos = 0; continue; }
    int l = lower_bound(uniq.begin(), uniq.end(), lo) - uniq.begin();
    int r = upper_bound(uniq.begin(), uniq.end(), hi-1) - uniq.begin() -1;
    if (l <= r && l < M && r >= 0) cards[i].pos = seg.query(l, r);
    else cards[i].pos = 0;
  }
  vector<int> idxs(N);
  iota(idxs.begin(), idxs.end(), 0);
  sort(idxs.begin(), idxs.end(), [&](int i, int j) { if (cards[i].hi != cards[j].hi) return cards[i].hi > cards[j].hi; return i < j; });
  Fenwick bit(K);
  ll ans = 0;
  int p = 0;
  for (int id : idxs) {
    ll hi = cards[id].hi;
    while (p < (int)Tpos.size() && Tpos[p].fr >= hi) {
      bit.add(Tpos[p].sc, 1);
      p++;
    }
    int pos = cards[id].pos;
    int cnt = bit.range_sum(pos+1, K);
    ll final_val;
    if (cards[id].lo == cards[id].hi) final_val = cards[id].lo;
    else if (pos > 0) {
      if (!(cnt & 1)) final_val = cards[id].hi;
      else final_val = cards[id].lo;
    } else {
      if (!(cnt & 1)) final_val = (cards[id].init_lo ? cards[id].lo : cards[id].hi);
      else final_val = (cards[id].init_lo ? cards[id].hi : cards[id].lo);
    }
    ans += final_val;
  }
  cout << ans;
}