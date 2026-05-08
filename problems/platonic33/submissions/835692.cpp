#include <bits/stdc++.h>
// #include "utils/dbg.h"
#define init ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
#define ALL(v) (v).begin(), (v).end()
#define el '\n'
#define sp ' '
#define ll long long
#define ull unsigned long long
#define ve vector
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<ll,ll>
using namespace std;
typedef string str;
#define name ""

int N = 200000, E, S = 200000;
vector<ll> g[200005];
vector<array<int, 2>> dist(200005, { INT_MAX, INT_MAX });

signed main() {
	init;
	//freopen(name".inp", "r", stdin);
	//freopen(name".out", "w", stdout);

	cin >> N >> E >> S;
	ll sum = 0, minodd = INT_MAX;
	for (int i = 1; i <= S; i++) {
		ll x;
		cin >> x;
		sum += x;
		if (x % 2) {
			minodd = min(minodd, x);
		}
	}

	for (int i = 1; i <= E; i++) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}

	queue<pair<int, int>> q;
	q.push({ 1, 0 });
	dist[1][0] = 0;

	while (!q.empty()) {
		int u = q.front().first, p = q.front().second;
		q.pop();
		for (auto v : g[u]) {
			if (dist[u][p] + 1 < dist[v][!p]) {
				dist[v][!p] = dist[u][p] + 1;
				q.push({ v, !p });
			}
		}
	}

	for (int i = 1; i <= N; i++) {
		bool flag = 0;
		for (int p = 0; p < 2; ++p) {
			int s = sum - (p == sum % 2 ? 0 : minodd);
			if (dist[i][p] <= s) {
				flag = 1;
			}
		}
		if (flag) cout << "Yes\n"; else cout << "No\n";
	}
}