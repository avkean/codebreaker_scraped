#include <bits/stdc++.h>
using namespace std;

#define MOD1 LONG_LONG_MAX
#define MOD2 998244353
#define fir first
#define sec second

#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b)

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

const int maxn = 100000 + 10;
int n, m;
vi adj[maxn];
ll w[maxn];

int son[maxn], id[maxn], fa[maxn], cnt, dep[maxn], siz[maxn], top[maxn];

//-------------------------------------- segment tree struct
struct node {
    int n;
    vll val, lazy;
    node(int size = 0) : n(size) {
        val.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }
    void apply(int ind, int l, int r, ll v) {
        val[ind] = (val[ind] + v * (r - l + 1)) % MOD1;
        lazy[ind] = (lazy[ind] + v) % MOD1;
    }
    void push(int ind, int l, int r) {
        if (lazy[ind]) {
            int mid = (l + r) >> 1;
            apply(ind << 1, l, mid, lazy[ind]);
            apply(ind << 1 | 1, mid + 1, r, lazy[ind]);
            lazy[ind] = 0;
        }
    }
    void build(vll &arr, int ind = 1, int l = 0, int r = -1) {
        if (r == -1) r = n - 1;
        if (l == r) {
            val[ind] = arr[l] % MOD1;
            return;
        }
        int mid = (l + r) >> 1;
        build(arr, ind << 1, l, mid);
        build(arr, ind << 1 | 1, mid + 1, r);
        val[ind] = (val[ind << 1] + val[ind << 1 | 1]) % MOD1;
    }
    void update(int ql, int qr, ll v, int ind = 1, int l = 0, int r = -1) {
        if (r == -1) r = n - 1;
        if (ql > r || l > qr) return;
        if (ql <= l && r <= qr) {
            apply(ind, l, r, v);
            return;
        }
        push(ind, l, r);
        int mid = (l + r) >> 1;
        update(ql, qr, v, ind << 1, l, mid);
        update(ql, qr, v, ind << 1 | 1, mid + 1, r);
        val[ind] = (val[ind << 1] + val[ind << 1 | 1]) % MOD1;
    }
    ll query(int ql, int qr, int ind = 1, int l = 0, int r = -1) {
        if (r == -1) r = n - 1;
        if (ql > r || l > qr) return 0;
        if (ql <= l && r <= qr) return val[ind];
        push(ind, l, r);
        int mid = (l + r) >> 1;
        return (query(ql, qr, ind << 1, l, mid) + query(ql, qr, ind << 1 | 1, mid + 1, r)) % MOD1;
    }
} root;
//--------------------------------------

// setting up heavy son
void dfs1(int x, int f, int d) {
    dep[x] = d;
    fa[x] = f;
    siz[x] = 1;
    int maxson = -1;
    REP(i, adj[x].size()) {
        int y = adj[x][i];
        if (y == f) continue;
        dfs1(y, x, d + 1);
        siz[x] += siz[y];
        if (siz[y] > maxson) son[x] = y, maxson = siz[y];
    }
}

// initialsing id and top
void dfs2(int x, int topf) {
    id[x] = cnt++;
    top[x] = topf;
    if (!son[x]) return;
    dfs2(son[x], topf);
    REP(i, adj[x].size()) {
        int y = adj[x][i];
        if (y == fa[x] || y == son[x]) continue;
        dfs2(y, y);
    }
}

inline ll qryPath(int x, int y) {
    ll ans = 0;
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]])
			swap(x, y);
        ans = (ans + root.query(id[top[x]], id[x])) % MOD1;
        x = fa[top[x]];
    }
    if (dep[x] > dep[y])
		swap(x, y);
    ans = (ans + root.query(id[x]+1, id[y])) % MOD1;
    return ans;
}

inline void updPath(int x, int y, ll k) {
    k %= MOD1;
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]])
			swap(x, y);
        root.update(id[top[x]], id[x], k);
        x = fa[top[x]];
    }
    if (dep[x] > dep[y])
		swap(x, y);
    root.update(id[x]+1, id[y], k);
}

inline ll qrySon(int x) {
    return root.query(id[x], id[x] + siz[x] - 1);
}

inline void updSon(int x, ll k) {
    root.update(id[x], id[x] + siz[x] - 1, k % MOD1);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> n;
    REP(i, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pushb(b);
        adj[b].pushb(a);
    }
    dfs1(1, 0, 1);
    dfs2(1, 1);
    cin>>m;
    root = node(n);
    REP(m) {
        int k, x, y, z;
        cin >> k;
        if (k == 1) {
            cin >> x >> y >> z;
            updPath(x, y, z);
        } else if (k == 2) {
            cin >> x >> y;
            cout << qryPath(x, y) << '\n';
        }
    }
}
