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

vector<int> g[204];
int cnt[205];

signed main() {
	init;
	//freopen(name".inp", "r", stdin);
	//freopen(name".out", "w", stdout);

	int n;
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int x, y;
		cin >> x >> y;
		g[x].pb(y);
		g[y].pb(x);
	}

	for (int i = 1; i <= n; i++) {
		cnt[g[i].size()]++;
	}
	vector<pair<int, int>> res;
	for (int i = 1; i <= 200; i++) {
		if (cnt[i]) {
			res.pb({ cnt[i], i });
		}
	}
	sort(ALL(res));
	cout << res[0].se << sp << res[1].se - 1;
}