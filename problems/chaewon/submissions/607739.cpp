#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define int long long
#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) RFOR(i, 0, n)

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
#define rev(x) x, vector<x>, greater<x>

const int INF = 1e8, MAXN = 1e5+5, LOGN = 20;

int n, m;
vvpii adj;
vi sub_size;
vi dist, num, cnt, depth;
vb removed;
vvpii ance;
vb vis;
int par[MAXN][LOGN];
int wei[MAXN][LOGN];
int tot = 0;

int get_sub_size(int u, int par = -1) {
	sub_size[u] = 1;
	for (auto [v, d] : adj[u]) {
		if (v == par || removed[v]) {
            continue;
        }
		sub_size[u] += get_sub_size(v, u);
	}
	return sub_size[u];
}

int get_centr(int u, int tree_size, int par = -1) {
	for (auto [v, d] : adj[u]) {
		if (v == par || removed[v]) {
            continue;
        }
		if (sub_size[v] * 2 > tree_size) {
			return get_centr(v, tree_size, u);
		}
	}
	return u;
}

void get_dists(int u, int centr, int cur_dist, int par = -1) {
	for (auto [v, d] : adj[u]) {
		if (v == par || removed[v]) {
			continue;
		}
		get_dists(v, centr, cur_dist + d, u);
	}
    //cerr<<u<<' '<<centr<<' '<<cur_dist<<endl;
	ance[u].pushb({centr, cur_dist});
}

void build(int u = 0) {
	int centr = get_centr(u, get_sub_size(u));
	for (auto [v, d] : adj[centr]) {
		if (removed[v]) {
			continue;
		}
		get_dists(v, centr, d, centr);
	}
	removed[centr] = true;
	for (auto [v, d] : adj[centr]) {
		if (removed[v]) {
			continue;
		}
		build(v);
	}
}

void update(int u, int sign) {
    tot += sign;
    num[u] += sign;
    int p = u;
	for (auto &[v, d] : ance[u]) {
		dist[v] += d * sign;
        num[v] += sign;
        cnt[p] += d * sign;
        p = v;
	}
}

int query(int u) {
	int ans = dist[u];
    int p = u;
	for (auto &[v, d] : ance[u]) {
		ans += (num[v] - num[p]) * d + dist[v] - cnt[p];
        //cerr<<(num[v] - num[p])<<' '<<d<<' '<<ans<<endl;
        p = v;
	}
	return ans;
}

void dfs(int node, int p, int weight, int d) {
    par[node][0] = p;
    depth[node] = d;
    wei[node][0] = weight;
    vis[node] = true;
    for (int i = 0; i < adj[node].size(); i++) {
        int child = adj[node][i].fir;
        int edgeWeight = adj[node][i].sec;
        if (child != p) {
            dfs(child, node, edgeWeight, d + 1);
        }
    }
}

void preprocess() {
    FOR(i, 1, LOGN) {
        REP(node, n) {
            if (par[node][i - 1] != -1) {
                par[node][i] = par[ par[node][i - 1] ][i - 1];
                wei[node][i] = wei[node][i-1] + wei[ par[node][i-1] ][i-1];
            }
        }
    }
}

int solve(int u, int v) {
    if (depth[u] < depth[v])
        swap(u, v);

    int diff = depth[u] - depth[v];
    int ans = 0;
    REP(i, LOGN) {
        if ((diff >> i) & 1) {
            ans += wei[u][i];
            u = par[u][i];
        }
    }
    if (u == v) {
        return ans;
    }
    RREP(i, LOGN) {
        if (par[u][i] != par[v][i]) {
            ans += wei[u][i];
            u = par[u][i];
            ans += wei[v][i];
            v = par[v][i];
        }
    }
    ans += wei[u][0];
    ans += wei[v][0];
    return ans;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
	cin >> n >> m;
    adj = vvpii(n);
	REP(i, n-1) {
		int a, b, w;
		cin >> a >> b >> w;
		a--, b--;
		adj[a].pushb(mp(b, w));
		adj[b].pushb(mp(a, w));
	}
    sub_size = vi(n, 0);
	ance = vvpii(n);
	removed = vis = vb(n, false);
	build();
    REP(i, n) {
        reverse(all(ance[i]));
    }
	dist = num = cnt = depth = vi(n, 0);
    dfs(0, -1, 0, 0);
    preprocess();
    vi arr(n);
    REP(i, n) {
        cin >> arr[i];
        if(arr[i]) {
            update(i, 1);
        }
    }
    /*
    REP(i, n) {
        cerr<<num[i]<<' ';
    }
    */
	REP(i, m) {
		int t;
		cin >> t;
		if (t == 1) {
            int x;
            cin>>x;
		    x--;
			update(x, (arr[x] == 0 ? 1 : -1));
            arr[x] ^= 1;
		} else {
            int x, y;
            cin>>x>>y;
            x--; y--;
            //cout<<query(x)<<' ';
			cout << (query(x) + query(y) - solve(x, y) * tot) / 2<< endl;
		}
	}
}