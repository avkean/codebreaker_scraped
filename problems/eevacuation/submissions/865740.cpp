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

const int MAXN = 1e6+5;

vvi adj(MAXN);
vi depth(MAXN, 0);

void dfs(int cur, int p) {
	for (int x: adj[cur]) {
		if (x == p or depth[x] > depth[cur]) continue;
		depth[x] = depth[cur]+1;
		dfs(x,cur);
	}
}

void solve() {
	int n = read(), m = read();
	for (int i = 0; i < m; i++) {
		int u = read();
		int v = read();
		adj[v].push_back(u);
	}
	for (int i = n; i > 0; i--) {
		if (depth[i]) continue;
		dfs(i, -1);
	}
	for (int i = 1; i <= n; i++) cout << depth[i] << ' ';
}

int32_t main() {
	fastio();
	solve();
	return 0;
}
