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

const ll NEG = -(1ll<<60);

struct Node {
  int id, sz, cnt, prior;
  bool is_entry;
  ll val, mx, add;
  Node *l, *r, *p;
  Node(int _id = 0, bool _is_entry = 0, ll _val = 0): id(_id), is_entry(_is_entry), val(_is_entry ? _val : 0), mx(_is_entry ? _val : NEG), sz(1), cnt(_is_entry ? 1 : 0), add(0), prior(rand()), l(0), r(0), p(0) {}
};

inline int sz(Node *t) { return t ? t->sz : 0; }
inline int cnt(Node *t) { return t ? t->cnt : 0; }
inline ll mx(Node *t) { return t ? t->mx : NEG; }

void apply_add(Node *t, ll delta) {
  if (!t) return;
  if (cnt(t) > 0) t->mx += delta;
  t->add += delta;
  if (t->is_entry) t->val += delta;
}

void push(Node *t) {
  if (!t || t->add == 0) return;
  if (t->l) apply_add(t->l, t->add);
  if (t->r) apply_add(t->r, t->add);
  t->add = 0;
}

void pull(Node *t) {
  if (!t) return;
  t->sz = 1 + sz(t->l) + sz(t->r);
  t->cnt = (t->is_entry ? 1 : 0) + cnt(t->l) + cnt(t->r);
  ll a = mx(t->l);
  ll b = t->is_entry ? t->val : NEG;
  ll c = mx(t->r);
  t->mx = max(a, max(b, c));
}

Node* merge(Node *a, Node *b) {
  if (!a) {
    if (b) b->p = 0;
    return b;
  }
  if (!b) {
    a->p = 0;
    return a;
  }
  if (a->prior > b->prior) {
    push(a);
    a->r = merge(a->r, b);
    if (a->r) a->r->p = a;
    pull(a);
    a->p = 0;
    return a;
  } else {
    push(b);
    b->l = merge(a, b->l);
    if (b->l) b->l->p = b;
    pull(b);
    b->p = 0;
    return b;
  }
}

void split(Node *t, int k, Node *&a, Node *&b) {
  if (!t) {
    a = b = 0;
    return;
  }
  push(t);
  int lsz = sz(t->l);
  if (k <= lsz) {
    split(t->l, k, a, t->l);
    if (t->l) t->l->p = t;
    b = t;
    b->p = 0;
    pull(b);
  } else {
    split(t->r, k - lsz - 1, t->r, b);
    if (t->r) t->r->p = t;
    a = t;
    a->p = 0;
    pull(a);
  }
}

Node* get_root(Node *t) {
  if (!t) return 0;
  while (t->p) t = t->p;
  return t;
}

void push_path(Node *t) {
  if (!t) return;
  vector<Node*> path;
  Node* cur = t;
  while (cur) {
    path.pb(cur);
    cur = cur->p;
  }
  for (int i = path.size()-1; i >= 0; --i) push(path[i]);
}

int index_of(Node *t) {
  push_path(t);
  int idx = sz(t->l);
  Node *cur = t;
  while (cur->p) {
    if (cur == cur->p->r) idx += 1 + sz(cur->p->l);
    cur = cur->p;
  }
  return idx;
}

void erase_one(multiset<ll> &ms, ll val) {
  auto it = ms.find(val);
  if (it != ms.end()) ms.erase(it);
}

void collect_roots(vector<Node*> &roots, vector<Node*> &nodes_in) {
  unordered_set<Node*> seen;
  for (Node *n : nodes_in) {
    Node *r = get_root(n);
    if (r && seen.insert(r).sc) roots.pb(r);
  }
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  srand(1234567);
  int N, Q;
  cin >> N >> Q;
  vector<ll> P(N+1), S(N+1);
  for (int i = 1; i <= N; ++i) cin >> P[i];
  for (int i = 1; i <= N; ++i) cin >> S[i];
  vector<tuple<int, int, ll>> queries(Q);
  for (int i = 0; i < Q; ++i) {
    int t, x;
    ll y;
    cin >> t >> x >> y;
    queries[i] = {t, x, y};
  }
  vector<int> nxt(N+1, 0);
  for (int i = 1; i <= N; ++i) {
    ll to = i + S[i];
    if (to <= N) nxt[i] = to;
    else nxt[i] = 0;
  }
  vector<ll> dp(N+1, 0);
  for (int i = N; i >= 1; --i) {
    if (nxt[i] == 0) dp[i] = P[i];
    else dp[i] = P[i] + dp[nxt[i]];
  }
  vector<Node*> in(N+1), out(N+1);
  for (int i = 1; i <= N; ++i) {
    in[i] = new Node(i, 1, dp[i]);
    out[i] = new Node(i, 0, 0);
  }
  vector<Node*> compRoot(N+1, 0);
  for (int i = 1; i <= N; ++i) compRoot[i] = merge(in[i], out[i]);
  auto sipbo = [&](Node *childRoot, int parent) -> Node* {
    Node *parentOut = out[parent];
    Node *rootP = get_root(parentOut);
    int pos = index_of(parentOut);
    Node *a, *b;
    split(rootP, pos, a, b);
    Node *merged = merge(a, childRoot);
    merged = merge(merged, b);
    return merged;
  };
  for (int i = 1; i <= N; ++i) if (nxt[i]) {
    Node *childRoot = get_root(in[i]);
    Node *parentRoot = get_root(in[nxt[i]]);
    Node *newRoot = sipbo(childRoot, nxt[i]);
  }
  vector<Node*> nodes_in;
  nodes_in.reserve(N);
  for (int i = 1; i <= N; ++i) nodes_in.pb(in[i]);
  vector<Node*> roots;
  collect_roots(roots, nodes_in);
  multiset<ll> comps;
  for (Node *r : roots) if (cnt(r) > 0) comps.insert(r->mx);
  auto get_global_max = [&]() -> ll {
    if (comps.empty()) return 0;
    return *comps.rbegin();
  };
  cout << get_global_max() << '\n';
  auto remove_component_of_node = [&](Node *node) {
    Node *root = get_root(node);
    if (root && cnt(root) > 0) erase_one(comps, root->mx);
  };
  auto insert_component_of_node = [&](Node *node) {
    Node *root = get_root(node);
    if (root && cnt(root) > 0) comps.insert(root->mx);
  };
  auto cnt_subtree = [&](int x) -> Node* {
    Node *any = in[x];
    Node *root = get_root(any);
    push_path(in[x]);
    push_path(out[x]);
    int lpos = index_of(in[x]);
    int rpos = index_of(out[x]);
    Node *a, *bc;
    split(root, lpos, a, bc);
    Node *mid, *c;
    split(bc, rpos - lpos + 1, mid, c);
    Node *remainder = merge(a, c);
    return mid;
  };
  auto lstp = [&](Node *mid, int parent) -> Node* {
    Node *parentOut = out[parent];
    Node *rootP = get_root(parentOut);
    push_path(parentOut);
    int pos = index_of(parentOut);
    Node *a, *b;
    split(rootP, pos, a, b);
    Node *merged = merge(a, mid);
    merged = merge(merged, b);
    return merged;
  };
  auto get_dp = [&](int u) -> ll {
    push_path(in[u]);
    return in[u]->val;
  };
  for (auto &qq : queries) {
    int t, x;
    ll y;
    tie(t, x, y) = qq;
    if (t == 1) {
      ll oldP = P[x];
      ll delta = y - oldP;
      if (delta != 0) {
        P[x] = y;
        Node *compNode = in[x];
        remove_component_of_node(compNode);
        Node *root = get_root(in[x]);
        push_path(in[x]);
        push_path(out[x]);
        int lpos = index_of(in[x]);
        int rpos = index_of(out[x]);
        Node *a, *bc;
        split(root, lpos, a, bc);
        Node *mid, *c;
        split(bc, rpos - lpos + 1, mid, c);
        apply_add(mid, delta);
        Node *merged = merge(a, merge(mid, c));
        if (merged) comps.insert(merged->mx);
      }
    } else {
      int oldNext = nxt[x];
      int newNext = (x + (int)y <= N ? x + (int)y : 0);
      if (oldNext == newNext) {
        S[x] = y;
        nxt[x] = newNext;
      } else {
        Node *mid = 0;
        if (oldNext != 0) {
          remove_component_of_node(in[oldNext]);
          push_path(in[oldNext]);
          ll dpOldParent = in[oldNext]->val;
          Node *rootOld = get_root(in[oldNext]);
          push_path(in[x]);
          push_path(out[x]);
          int lpos = index_of(in[x]);
          int rpos = index_of(out[x]);
          Node *a, *bc;
          split(rootOld, lpos, a, bc);
          Node *midnode, *c;
          split(bc, rpos - lpos + 1, midnode, c);
          Node *remainder = merge(a, c);
          if (remainder) comps.insert(remainder->mx);
          mid = midnode;
          if (mid) apply_add(mid, -dpOldParent);
        } else {
          Node *rootCur = get_root(in[x]);
          remove_component_of_node(in[x]);
          push_path(in[x]);
          push_path(out[x]);
          int lpos = index_of(in[x]);
          int rpos = index_of(out[x]);
          Node *a, *bc;
          split(rootCur, lpos, a, bc);
          Node *midnode, *c;
          split(bc, rpos - lpos + 1, midnode, c);
          Node *remainder = merge(a, c);
          if (remainder) comps.insert(remainder->mx);
          mid = midnode;
        }
        S[x] = y;
        nxt[x] = newNext;
        if (newNext != 0) {
          remove_component_of_node(in[newNext]);
          push_path(in[newNext]);
          ll dpNewParent = in[newNext]->val;
          if (mid) apply_add(mid, dpNewParent);
          Node *rootNew = get_root(in[newNext]);
          push_path(out[newNext]);
          int pos = index_of(out[newNext]);
          Node *a, *b;
          split(rootNew, pos, a, b);
          Node *merged = merge(a, merge(mid, b));
          if (merged) comps.insert(merged->mx);
        } else {
          if (mid) comps.insert(mid->mx);
        }
      }
    }
    cout << get_global_max() << '\n';
  }
}