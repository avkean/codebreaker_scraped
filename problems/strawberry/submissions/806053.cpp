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

const ll INF = 2e18;
const int MAXN = 1505;

ll pos[MAXN], spd[MAXN];
ll dp[2][MAXN];
ll res[MAXN];
vector<ll> multiples[MAXN];

struct Line {
  ll m, c;
  ll eval(ll x) const { return m * x + c; }
};

struct Node {
  int lRange, rRange, mid;
  Line ln;
  Node *left, *right;
  Node(int l, int r) {
    lRange = l;
    rRange = r;
    mid = (l+r) >> 1;
    ln = {0, INF};
    if (l != r) {
      left = new Node(l, mid);
      right = new Node(mid+1, r);
    }
  }
  void update(Line newLine) {
    ll curmid = ln.eval(pos[mid]);
    ll newmid = newLine.eval(pos[mid]);
    if (newmid < curmid) swap(ln, newLine);
    if (lRange == rRange || newLine.c == INF) return;
    if (newLine.eval(pos[lRange]) < ln.eval(pos[lRange])) left->update(newLine);
    else if (newLine.eval(pos[rRange]) < ln.eval(pos[rRange])) right->update(newLine);
  }
  ll query(int p) {
    ll best = ln.eval(pos[p]);
    if (lRange == rRange || ln.c == INF) return best;
    if (p <= mid) return min(best, left->query(p));
    else return min(best, right->query(p));
  }
  void clear() {
    ln = {0, INF};
    if (lRange != rRange) {
      left->clear();
      right->clear();
    }
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, Q;
  cin >> N >> Q;
  for (int i = 1; i < N; ++i) cin >> pos[i] >> spd[i];
  cin >> pos[N];
  bool curr = 0;
  for (int i = 1; i <= N; ++i) dp[curr][i] = INF;
  dp[curr][1] = 0;
  Node *root = new Node(1, N);
  for (int str = 1; str < N; ++str) {
    curr = !curr;
    root->clear();
    for (int i = str+1; i <= N; ++i) {
      Line ln = {spd[i-1], dp[!curr][i-1] - pos[i-1] * spd[i-1]};
      root->update(ln);
      dp[curr][i] = min(INF, root->query(i));
    }
    res[str] = dp[curr][N];
  }
  for (int k = 1; k < N; ++k) {
    multiples[k].pb(res[k]);
    for (int mult = 2*k; mult < N; mult += k) {
      multiples[k].pb(min(multiples[k].back(), res[mult]));
    }
  }
  while (Q--) {
    ll A, B;
    cin >> A >> B;
    if (A >= N || multiples[A].back() > B) {
      cout << -1 << '\n';
      continue;
    }
    int idx = lower_bound(multiples[A].begin(), multiples[A].end(), B, greater<ll>()) - multiples[A].begin();
    cout << (idx + 1) * A << '\n';
  }
}