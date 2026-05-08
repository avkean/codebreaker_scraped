// by szh
#include<bits/stdc++.h>
using namespace std;

typedef long long LL;
typedef double DD;

#define int LL
#define F first
#define S second
#define pii pair<LL, LL>
#define pb push_back
#define debug(x) cerr << #x << "=" << x << endl
#define pq priority_queue
#define inf 0x3f
#define rep(i,a,b) for (int i=a; i < (b); i++)
#define MP make_pair
#define SZ(x) (static_cast<int>(x.size()))
#define MOD 1000000007
#define ALL(x) x.begin(), x.end()
void inc(int &a, int b) {a = (a+b)%MOD;}
void dec(int &a, int b) {a = (a-b+MOD)%MOD;}
int prod(int a,int b) {return LL(a)*LL(b)%MOD;}
int lowbit(int x) {return x&(-x);}

const int maxn = 2e5 + 10;

int n, m, _;
vector <int> edge[maxn];
int dep[maxn], fa[20][maxn];
set <pii> delta[maxn];
int tree[maxn << 2], add[maxn << 2];

struct tourist{
  int l, r, c, t;
  bool operator < (const tourist &y) const {
	if (l != y.l) return l < y.l;
	else if (r != y.r) return r < y.r;
	else if (c != y.c) return c < y.c;
	return t < y.t;
  }
  tourist () {}
  tourist (int l, int r, int c, int t): l(l), r(r), c(c), t(t){}
};

set <tourist> vec;
int sum[maxn];

void dfs(int u, int faa) {
  if (faa == -1) dep[u] = 0;
  else dep[u] = dep[faa] + 1;
  fa[0][u] = faa;
  rep(i, 1, 20) {
	if (fa[i - 1][u] == -1) continue;
	fa[i][u] = fa[i - 1][fa[i - 1][u]];
  }
  for (int v : edge[u]) {
	if (v == faa) continue;
	dfs(v, u);
  }
}

int getlca(int x, int y) {
  if (dep[x] < dep[y]) swap(x, y);
  for (int i = 19; i >= 0; i--) if (dep[x] - dep[y] >= (1 << i)) {
	x = fa[i][x];
  }
  if (x == y) return x;
  for (int i = 19; i >= 0; i--) 
    if (fa[i][x] != fa[i][y]) {
      x = fa[i][x];
      y = fa[i][y];
	}
  return fa[0][x];
}

int getdis(int x, int y) {
  int tmp = getlca(x, y);
  //debug(x), debug(y), debug(tmp);
  return dep[x] + dep[y] - 2 * dep[tmp];
}

void push_down(int c) {
  tree[c << 1] += add[c];
  add[c << 1] += add[c];
  tree[c << 1 | 1] += add[c];
  add[c << 1 | 1] += add[c];
  add[c] = 0;
}

void update(int c, int cl, int cr, int l, int r, int val) {
  if (l <= cl and cr <= r) {
	tree[c] += val;
	add[c] += val;
	return;
  }
  push_down(c);
  int mid = cl + cr >> 1;
  if (l <= mid) update(c << 1, cl, mid, l, r, val);
  if (r > mid) update(c << 1 | 1, mid + 1, cr, l, r, val);
}

int query(int c, int cl, int cr, int pos) {
  if (cl == cr) return tree[c];
  push_down(c);
  int mid = cl + cr >> 1;
  if (pos <= mid) return query(c << 1, cl, mid, pos);
  else return query(c << 1 | 1, mid + 1, cr, pos);
}

int getdelta(int c, int t) {
  if (delta[c].empty()) return 0;
  int ret = sum[c];
  auto it = delta[c].upper_bound(MP(t, LL(1e18)));
  if (it != delta[c].begin()) {
	it--;
	ret -= (*it).S;
  }
  return ret;
}

signed main() {
  std::ios::sync_with_stdio(false); cin.tie(0);
  memset(fa, -1, sizeof(fa));
  
  cin >> n >> m >> _;
  rep(i, 0, m) {
	int x; cin >> x;
	x--;
	vec.insert(tourist(i, i, x, -1));
  }
  //for (auto it : vec) debug(it.c), debug(it.t);
  rep(i, 1, n) {
	int u, v;
	cin >> u >> v;
	u--, v--;
	edge[u].pb(v);
	edge[v].pb(u);
  }
  dfs(0, -1);
  rep(w, 0, _) {
	char c; cin >> c;
	if (c == 't') {
	  int l, r, p;
	  cin >> l >> r >> p;
	  l--, r--, p--;
	  auto it = vec.upper_bound(tourist(l, 1e18, 1e18, 1e18));
	  assert(it != vec.begin());
	  it--;
	  while (it != vec.end()) {
		auto cur = (*it);
		if (cur.l > r) break;
		if (cur.l < l and r < cur.r) {
		  assert(l - 1 < cur.r);
		  vec.insert({cur.l, l - 1, cur.c, cur.t});
		  vec.insert({r + 1, cur.r, cur.c, cur.t});
		  update(1, 0, m - 1, l, r, getdelta(cur.c, cur.t) - getdis(cur.c, p));
		} else if (cur.l < l) {
		  assert(l - 1 < cur.r);
		  vec.insert({cur.l, l - 1, cur.c, cur.t});
		  update(1, 0, m - 1, l, cur.r, getdelta(cur.c, cur.t) - getdis(cur.c, p));
		} else if (r < cur.r) {
		  vec.insert({r + 1, cur.r, cur.c, cur.t});
		  update(1, 0, m - 1, cur.l, r, getdelta(cur.c, cur.t) - getdis(cur.c, p));
		} else {
		  update(1, 0, m - 1, cur.l, cur.r, getdelta(cur.c, cur.t) - getdis(cur.c, p));
	    }
		it = vec.erase(it);
	  }
	  vec.insert(tourist(l, r, p, w));
	}
	else if (c == 'e') {
	  int p, d; cin >> p >> d;
	  p--;
	  sum[p] += d;
	  delta[p].insert({w, sum[p]});
	}
	else {
	  int u; cin >> u;
	  u--;
	  int ret = query(1, 0, m - 1, u);
	  //debug(ret);
	  auto it = vec.upper_bound(tourist(u, 1e18, 1e18, 1e18));
	  assert(it != vec.begin());
	  it--;
	  int c = (*it).c, t = (*it).t;
	  ret += getdelta(c, t);
	  cout << ret << "\n";
    }
    assert(!vec.empty());
  }
  return 0;
}
