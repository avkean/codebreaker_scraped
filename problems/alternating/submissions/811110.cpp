#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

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

int N;
struct Segment {
  int id, pos, start, len;
  bool dir = 0;
  set<Segment*> children;
  Segment(int id_, int s, int l): id(id_), start(s), len(l) {}
  bool inside(const Segment& o) const {
    int d = (start - o.start + N) % N;
    return d + len <= o.len;
  }
  void assign_children() {
    for (auto* c : children) c->dir = !dir;
  }
  void assign(bool d) {
    dir = d;
    assign_children();
  }
}; 

void assign_children(vector<Segment>& segs) {
  for (auto &s : segs) s.assign_children();
} 

void assign_alternating(vector<Segment*>& roots, int shift) {
  int k = roots.size();
  for (int i = 0; i < k; ++i) roots[(i+shift) % k]->assign(i&1);
}

bool check_partial(const vector<Segment>& segs, int L, int R, bool want) {
  int hi = segs[L].start;
  int n = segs.size();
  int cnt = (R - L + n - 1) % n + 1;
  for (int i = 0; i < cnt; ++i) {
    int j = (L + i) % n;
    if (segs[j].dir != want) continue;
    int s = segs[j].start;
    if (j < L) s += N;
    if (s > hi) return 0;
    mxto(hi, s + segs[j].len);
  }
  int end = segs[R].start;
  if (R <= L) end += N;
  return end <= hi;
} 

bool check_all(const vector<Segment>& segs) {
  int m = segs.size();
  for (int d = 0; d < 2; ++d) {
    int hi = 0;
    for (int i = 0; i < 2*m; ++i) {
      int j = i % m;
      if (segs[j].dir != d) continue;
      int s = segs[j].start;
      if (i < m) s -= N;
      if (s > hi) return 0;
      mxto(hi, s + segs[j].len);
    } 
    if (hi < N) return 0;
  }
  return 1;
}

void output(const vector<Segment>& segs) {
  vector<char> ans(segs.size());
  for (auto& s : segs) ans[s.id] = char('0' + s.dir);
  for (char c : ans) cout << c;
} 

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int M; cin >> N >> M;
  vector<Segment> segs;
  for (int i = 0; i < M; ++i) {
    int a, b;
    cin >> a >> b;
    segs.emplace_back(i, a-1, (b-a+N)%N + 1);
  }
  sort(segs.begin(), segs.end(), [](auto& A, auto& B) {
    if (A.start != B.start) return A.start < B.start;
    return A.len > B.len;
  });
  for (int i = 0; i < M; ++i) segs[i].pos = i;
  vector<Segment*> roots;
  Segment* cur = &segs[0];
  for (int i = 1; i < 2*M; ++i) {
    Segment* nxt = &segs[i % M];
    if (nxt != cur && nxt->inside(*cur)) cur->children.insert(nxt);
    else {
      cur = nxt;
      if (i >= M) roots.pb(cur);
    }
  }
  int k = roots.size();
  if (k % 2 == 0) {
    assign_alternating(roots, 0);
    assign_children(segs);
    if (check_all(segs)) output(segs);
    else cout << "impossible";
    return 0;
  }
  for (int i = 0; i < k; ++i) {
    auto* A = roots[i];
    auto* B = roots[(i+1)%k];
    auto* C = roots[(i+2)%k];
    auto* D = roots[(i+3)%k];
    A->assign(0);
    B->assign(1);
    C->assign(1);
    D->assign(0);
    if (check_partial(segs, A->pos, D->pos, 0)) {
      assign_alternating(roots, (i+2)%k);
      assign_children(segs);
      if (check_all(segs)) output(segs);
      else cout << "impossible";
      return 0;
    }
  }
  cout << "impossible";
}