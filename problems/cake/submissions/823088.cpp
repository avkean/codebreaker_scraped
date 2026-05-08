#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define max(...)                                                               \
  ([](auto &&...args) { return (std::max)({args...}); }(__VA_ARGS__))
#define forp(var, start, end)                                                  \
  for (int var = (start); (start) < (end) ? var < (end) : var > (end);         \
       (start) < (end) ? var++ : var--)
#define ceildiv(a, b) ((a) / (b) + ((a) % (b) != 0 && ((a) > 0) == ((b) > 0)))
#ifndef ABCDEFG 
  #define endl "\n"
  #define start ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#else 
  #define start ;
#endif

vector<int> v;

struct node{
  int s, e,m;
  int val; //0-indexed
  node *l, *r;
  node (int S, int E){
    s = S, e = E, m = (S+E) >> 1;
    if (s == e){
      l = r = nullptr;
      val = v[s];
    } else {
      l = new node(s, m);
      r = new node(m+1, e);
      val = max(l->val, r->val);
    }
  }
  pi rq(int ql, int qr, int v){
    if (ql > e || qr < s || val < v) return {-1, -1};
    if (s ==e) return {val, s};
    pi rv = r->rq(ql, qr, v);
    if (rv.first == -1) return l->rq(ql, qr, v);
    else return rv;
  }
  pi lq(int ql, int qr, int v){
    if (ql > e || qr < s || val < v) return {-1, -1};
    if (s ==e) return {val, s};
    pi lv = l->lq(ql, qr, v);
    if (lv.first == -1) return r->lq(ql, qr, v);
    else return lv;
  }
  void update(int idx, int v){
    if (s == e){
      val = v;
    } else {
      if (idx <= m) l->update(idx, v);
      else r->update(idx, v);
      val = max(l->val, r->val);
    }
  }
  int query_max(int ql, int qr){
    if (ql > e || qr < s) return LLONG_MIN;
    if (ql <= s && qr >= e) return val;
    else return max(l->query_max(ql, qr), r->query_max(ql, qr));
  }
};

int32_t main() {
  start;
  int n, a;
  cin >> n >> a;
  a--;
  int t = min(n, 10ll);
  vector<int> top(t);
  v.resize(n);
  vector<pi>initial(n);
  forp(i, 0, n){
    cin >> v[i];
    initial[i] = {v[i], i};
  }
  sort(initial.rbegin(), initial.rend());
  forp(i, 0, t){
    top[i] = initial[i].second;
  }
  node *root = new node(0, n-1);

  int cmax = n+10;
  int q;
  cin >> q;
  while (q--){
    char c;
    cin >> c;
    if (c == 'E'){
      int i,e ;
      cin >> i >> e;
      i--;
      forp(k, 0, t){
        if (top[k] == i){
          top.erase(top.begin() + k);
          break;
        }
      }
      top.insert(top.begin()+(e-1), i);
      if (top.size() > t){
        top.pop_back();
      }
      cmax += 20;
      forp(k, 0, t){
        int idx = top[k];
        v[idx] = cmax - k;
        root->update(idx, v[idx]);
      }
    } else {
      int b;
      cin >> b;
      b--;
      if (b > a){
        int mmm = root->query_max(a+1, b);
        cout << b-root->rq(0, a-1, mmm).second-1 << endl;
      } else {
        int mmm = root->query_max(b, a - 1);
        int t = root->lq(a + 1, n - 1, mmm).second;
        if (t == -1) t = n;
        cout << t - b - 1 << endl;
      }
    }
  }
}
