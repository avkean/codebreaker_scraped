#include <bits/stdc++.h>
using namespace std;

#define int long long

int n, m;
vector<int> parent, r, siz, ans;
vector<pair<int, int>> conns;

void make(int v) {
	parent[v] = v;
	r[v] = 0;
	siz[v] = 1;
}

int find(int v) {
	if (v == parent[v]) return v;
	return parent[v] = find(parent[v]);
}

void unite(int a, int b) {
	a = find(a); b = find(b);
	if (a!= b) {
		if (r[a] < r[b]) swap(a, b);
		parent[b] = a;
		if (r[a] == r[b]) r[a]++;
		int tmp = siz[a] + siz[b];
		siz[a] = tmp; siz[b] = tmp;
	}
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> n >> m;
	int num = 0;
	for (int i = 0; i < n; i++) num += i;
	
	conns.resize(m);
	parent.resize(n+1);
	siz.resize(n+1);
	r.resize(n+1);
	
	for (int i = 0; i < m; i++) {
		cin >> conns[i].first >> conns[i].second;
	}
	
	for (int i = 1; i <= n; i++) make(i);
	
	reverse(conns.begin(), conns.end());
	
	ans.resize(1);
	ans[0] = num;
	for (int i = 0; i < m; i++) {
		int x = conns[i].first; 
		int y = conns[i].second;
		x = find(x); y = find(y);
		if (x!= y) {
			num -= siz[find(x)] * siz[find(y)];
			unite(x, y);
		}
		ans.push_back(max(num, 0LL));
	}
	
	reverse(ans.begin(), ans.end());
	for (int i = 1; i < (int)ans.size(); i++) {
		cout << ans[i] << '\n';
	}
}