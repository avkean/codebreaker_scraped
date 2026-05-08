#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define srtvc(a) sort(all(a))
#define bcsrtvc(a) sort(all(a), greater<__typeof__(a[0])>())
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define pii pair<int, int>
#define vc vector
#define dq deque
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

struct Range {
  int l, r, val;
};

struct Line {
  int m = 0, c = LLONG_MIN;
  int eval(int x) { return m*x + c; }
};

struct LiChao {
  int s, e, m;
  Line val;
  LiChao *left = nullptr, *right = nullptr;
  LiChao(int _s, int _e) : s(_s), e(_e), m((_s+_e)/2), val({0, LLONG_MIN}) {
    if (s != e) {
      left = new LiChao(s, m);
      right = new LiChao(m+1, e);
    }
  }
  void insert(Line newLine) {
    bool lo = val.eval(s) < newLine.eval(s);
    bool mid = val.eval(m) < newLine.eval(m);
    bool hi = val.eval(e) < newLine.eval(e);
    if (mid) swap(val, newLine);
    if (s == e || lo == hi) return;
    if (lo != mid) left->insert(newLine);
    else right->insert(newLine);
  }
  void insertRange(int qs, int qe, Line newLine) {
    if (qs > e || qe < s) return;
    if (qs <= s && e <= qe) insert(newLine);
    else {
      left->insertRange(qs, qe, newLine);
      right->insertRange(qs, qe, newLine);
    }
  }
  int query(int x) {
    int res = val.eval(x);
    if (s == e) return res;
    if (x <= m) return max(res, left->query(x));
    else return max(res, right->query(x));
  }
};

struct RMQ {
  int s, e, m;
  int val;
  RMQ *left = nullptr, *right = nullptr;
  RMQ(int _s, int _e, const vc<int> &arr) : s(_s), e(_e), m((_s+_e)/2) {
    if (s == e) val = arr[s];
    else {
      left = new RMQ(s, m, arr);
      right = new RMQ(m+1, e, arr);
      val = min(left->val, right->val);
    }
  }
  int query(int qs, int qe) {
    if (qs > e || qe < s) return LLONG_MAX;
    if (qs <= s && e <= qe) return val;
    return min(left->query(qs, qe), right->query(qs, qe));
  }
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vc<int> a(n+2), b(n+2);
  rep(i, 1, n+1) cin >> a[i] >> b[i];
  RMQ rmqB(1, n, b);
  int ans = 0;
  rep(pass, 0, 2) {
    LiChao tree(0, n+5);
    reverse(a.begin()+1, a.begin()+n+1);
    reverse(b.begin()+1, b.begin()+n+1);
    vc<Range> rangesA, rangesB;
    vc<int> stk = {0};
    rep(i, 1, n+2) {
      while (sz(stk) && a[stk.back()] > a[i]) {
        int val = a[stk.back()];
        stk.ppb();
        int l = stk.back()+1;
        int r = i-1;
        rangesA.pb({l, r, val});
        if (pass) mxto(ans, val*(r-l+1)*rmqB.query(l, r));
      }
      stk.pb(i);
    }
    stk = {0};
    rep(i, 1, n+2) {
      while (sz(stk) && b[stk.back()] > b[i]) {
        int val = b[stk.back()];
        stk.ppb();
        int l = stk.back()+1;
        int r = i-1;
        rangesB.pb({l, r, val});
      }
      stk.pb(i);
    }
    sort(all(rangesA), [](const Range &x, const Range &y){ return x.r < y.r; });
    sort(all(rangesB), [](const Range &x, const Range &y){ return x.r < y.r; });
    int posB = 0;
    for (auto rA : rangesA) {
      while (posB < sz(rangesB) && rangesB[posB].r <= rA.r) {
        auto rB = rangesB[posB++];
        tree.insertRange(rB.l, rB.r, Line{-rB.val, (rB.r+1)*rB.val});
        tree.insertRange(0, rB.l-1, Line{0, (rB.r-rB.l+1)*rB.val});
      }
      mxto(ans, rA.val * tree.query(rA.l));
    }
  }
  cout << ans;
}