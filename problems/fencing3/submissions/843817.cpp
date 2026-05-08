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

const int MAXN = 2e5+5;

int N, Q;
int A[MAXN], val[MAXN];
ll SS[MAXN];

int CMID, FMID;

struct Node {
  int s, e, m;
  Node *l, *r;
  ll sum0 = 0, sum1 = 0;
  ll idx0 = 0, idx1 = 0;
  ll cnt0 = 0, cnt1 = 0;
  bool flip = 0, neg = 0;
  pair<ll, ll> line = {0, 0};
  Node(int S, int E) {
    s = S; e = E; m = (s+e) >> 1;
    if (s != e) {
      l = new Node(s, m);
      r = new Node(m+1, e);
      pull();
    } else {
      if (val[s] == 0) {
        sum0 = SS[s];
        idx0 = s;
        cnt0 = 1;
      } else {
        sum1 = SS[s];
        idx1 = s;
        cnt1 = 1;
      }
    }
  }
  void pull() {
    sum0 = l->sum0 + r->sum0;
    sum1 = l->sum1 + r->sum1;
    idx0 = l->idx0 + r->idx0;
    idx1 = l->idx1 + r->idx1;
    cnt0 = l->cnt0 + r->cnt0;
    cnt1 = l->cnt1 + r->cnt1;
  }
  void apply_flip() {
    swap(sum0, sum1);
    swap(idx0, idx1);
    swap(cnt0, cnt1);
    flip ^= 1;
  }
  void apply_neg() {
    sum0 *= -1;
    sum1 *= -1;
    neg ^= 1;
    line.fr *= -1;
    line.sc *= -1;
  }
  void apply_line(pair<ll, ll> L) {
    line.fr += L.fr;
    line.sc += L.sc;
    sum0 += idx0 * L.fr + cnt0 * L.sc;
    sum1 += idx1 * L.fr + cnt1 * L.sc;
  }
  void push() {
    if (s == e) return;
    if (neg) {
      l->apply_neg();
      r->apply_neg();
      neg = 0;
    }
    if (line.fr != 0 || line.sc != 0) {
      l->apply_line(line);
      r->apply_line(line);
      line = {0, 0};
    }
    if (flip) {
      l->apply_flip();
      r->apply_flip();
      flip = 0;
    }
  }
  void range_flip(int L, int R) {
    if (R < s || e < L) return;
    if (L <= s && e <= R) {
      apply_flip();
      return;
    }
    push();
    l->range_flip(L, R);
    r->range_flip(L, R);
    pull();
  }
  void range_neg(int L, int R) {
    if (R < s || e < L) return;
    if (L <= s && e <= R) {
      apply_neg();
      return;
    }
    push();
    l->range_neg(L, R);
    r->range_neg(L, R);
    pull();
  }
  void range_add_line(int L, int R, pair<ll, ll> Lf) {
    if (R < s || e < L) return;
    if (L <= s && e <= R) {
      apply_line(Lf);
      return;
    }
    push();
    l->range_add_line(L, R, Lf);
    r->range_add_line(L, R, Lf);
    pull();
  }
  ll query_point(int pos) {
    if (s == e) return max(sum0, sum1);
    push();
    if (pos <= m) return l->query_point(pos);
    else return r->query_point(pos);
  }
} *root;

void update_prefix(int idx) {
  if (idx <= 0) return;
  ll ones = root->query_point(idx);
  ll zeros = idx - ones;
  root->range_neg(1, idx);
  root->range_add_line(1, idx, {1, 0});
  root->range_add_line(idx+1, CMID-1, {0, zeros - ones});
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> Q;
  for (int i = 1; i <= N; ++i) {
    cin >> A[i];
    A[i] ^= 1;
  }
  CMID = (N+1) / 2;
  if ((N+1) % 2) CMID++;
  FMID = (N+1) / 2;
  for (int i = CMID-1; i >= 1; --i) val[i] = A[i];
  for (int i = FMID+1; i <= N; ++i) SS[i-CMID+1] = SS[i-CMID] + A[i];
  root = new Node(1, CMID-1);
  cout << root->sum1 << '\n';
  while (Q--) {
    int l, r;
    cin >> l >> r;
    int L1 = l, R1 = min(CMID-1, r);
    if (L1 <= R1) {
      root->range_flip(1, R1);
      if (L1 >= 0) root->range_flip(1, L1-1);
    }
    int L2 = max(l, FMID+1), R2 = r;
    L2 -= (CMID-1);
    R2 -= (CMID-1);
    mnto(R2, CMID-1);
    if (L2 <= R2) {
      update_prefix(R2);
      update_prefix(L2-1);
    }
    cout << root->sum1 << '\n';
  }
}