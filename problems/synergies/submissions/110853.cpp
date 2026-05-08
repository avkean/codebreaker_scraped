#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <cassert>
#include <random>
#include <queue>
#include <stack>

using namespace std;

#define For(i , a , b) for (int i = a , _b = b ; i <= _b ; ++i)
#define Ford(i , a  ,b) for (int i = a , _b = b : i >= _b ; --i)
#define Rep(i , n) for (int i = 0 , _n = n ; i < _n ; ++i)
#define sz(A) ((int)A.size())
#define LL(x) (x << 1)
#define RR(x) ((x << 1) | 1)

typedef pair<int , int> pt;
const int maxn = 2000000 + 123;
int n, m;

struct edge {
	int u, v;
	bool important;

	edge(int u, int v, bool important = false): u(u), v(v), important(important) {
	}

	int other(int x) {
		return u ^ v ^ x;
	}
};
std::vector<edge> e;
std::vector<int> V[maxn];
int deg[maxn];

void readData() {
	cin >> m;
	n = 1000001;

	For(i, 1, m) {
		int lo, hi; cin >> lo >> hi;
		++hi;
		e.push_back(edge(lo, hi, true));
		V[lo].emplace_back(sz(e) - 1);
		V[hi].emplace_back(sz(e) - 1);
		++deg[lo];
		++deg[hi];
	}
}

char ans[maxn];
bool was[maxn];

void dfs(int u) {
	while (sz(V[u])) {
		int id = V[u].back();
		V[u].pop_back();
		if (was[id]) continue;
		was[id] = true;
		int v = e[id].other(u);
		if (e[id].important) {
			if (u < v) ans[id] = 'A'; else ans[id] = 'B';
		}
		dfs(v);
	}
}

void process() {
	std::vector<int> odd(0);
	For(i, 1, n + 1) if (deg[i] & 1) odd.push_back(i);
	for (int i = 0; i < sz(odd); i += 2) {
		e.push_back(edge(odd[i], odd[i + 1]));
		V[odd[i]].push_back(sz(e) - 1);
		V[odd[i + 1]].push_back(sz(e) - 1);
	}

	For(i, 1, n + 1) {
		dfs(i);
	}

	For(id, 0, m - 1) cout << ans[id];
	cout << endl;
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	readData();
	process();

	return 0;

}