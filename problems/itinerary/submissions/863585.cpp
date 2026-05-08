#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <queue>
#include <deque>
#include <bitset>
#include <tuple>
#include <utility>
#include <numeric>
#include <functional>
#include <limits>
#include <climits>
#include <cassert>
#include <cstring>
#include <random>
#include <chrono>
#include <fstream>
using namespace std;

#define int long long
#define endl "\n"

void fastio() {
	ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
}

typedef vector<int> vi;
typedef vector<pair<int,int>> vii;
typedef vector<vector<int>> vvi;
typedef vector<vector<pair<int,int>>> vvii;
typedef vector<bool> vb;
typedef vector<vector<char>> vvc;
typedef vector<char> vc;
typedef deque<int> di;
typedef set<int> si;
typedef set<pair<int,int>> sii;
typedef multiset<int> msi;
typedef map<int,int> mii;
typedef unordered_map<int,int> umii;
typedef priority_queue<int> pi;
typedef priority_queue<int, vector<int>, greater<int>> pqMin;
typedef priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pqDij;

int read() {
    int x = 0, f = 1;
    char c = getchar_unlocked();
    while (c < '0' || c > '9') {
        if (c == '-') f = -1;
        c = getchar_unlocked();
    }
    while (c >= '0' && c <= '9') {
        x = x*10 + (c - '0');
        c = getchar_unlocked();
    }
    return x * f;
}

const int MAXN = 2e5 + 5;
const int logn = 20;
int n, m;
vvi adj(MAXN), twok(MAXN, vi(logn, 0));
int visited[MAXN], depth[MAXN], iti[2*MAXN];
vi ans(MAXN, -1);
bool killed = false;
void kill() {killed = true; for (int i = 0; i < n; i++) cout << 0 << endl;}

void dfs(const int& cur, const int &p) {
	twok[cur][0] = p;
	for (int &x: adj[cur]) {
		if (x == p) continue;
		depth[x] = depth[cur] + 1;
		dfs(x, cur);
	}
}

void build() {
	for (int i = 1; i < logn; i++) {
		for (int j = 1; j <= n; j++) {
			if (!twok[j][i-1]) continue;
			twok[j][i] = twok[ twok[j][i-1] ][i-1];
		}
	}
}

int kthpar(int x, const int &k) {
    for (int i = 0; i < logn; i++) {
		if ((1 << i) & k) x = twok[x][i];
	}
    return x;
}

int lca(int a, int b) {
	if (depth[a] < depth[b]) swap(a,b);
	a = kthpar(a, depth[a] - depth[b]);
	if (a == b) return a;
	for (int i = logn - 1; i >= 0; i--) {
		if (twok[a][i] == twok[b][i]) continue;
		a = twok[a][i]; b = twok[b][i];
	}
	return twok[a][0];
}

void itiwalk(int a, int b) {
	if (depth[a] < depth[b]) swap(a,b);
	while (depth[a] > depth[b]) {
		visited[a]++;
		if (visited[a] > 2) {kill(); return;}
		a = twok[a][0]; 
	}
}

void mark() {
	for (int i = 1; i < m; i++) {
		int anc = lca(iti[i], iti[i-1]);
		itiwalk(iti[i],anc); itiwalk(iti[i-1], anc);
		if (killed) return;
	}
}

void fill(vi &v, int x) {
	for (int &i: v) ans[i] = x;
}

void walk(int a) {
	vi chain;
	while (depth[a]) {
		chain.push_back(a);
		if (visited[a] >= 2) {fill(chain, 0); return;}
		if (ans[twok[a][0]] != -1) {fill(chain, ans[twok[a][0]]); return;}
		a = twok[a][0];
	}
	fill(chain, 1);
}

void solve() {
	cin >> n >> m;
	for (int i = 0; i < n-1; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	for (int i = 0; i < m; i++) cin >> iti[i];
	depth[iti[0]] = 0;
	dfs(iti[0], 0);
	build();
	mark();
	if (killed) return;
	for (int i = 1; i <= n; i++) if (ans[i] == -1) walk(i);
	ans[iti[0]] = 1;
	for (int i = 1; i <= n; i++) cout << ans[i] << endl;
}

int32_t main() {
	fastio();
	solve();
	return 0;
}