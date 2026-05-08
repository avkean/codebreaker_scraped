/*
  ____       _      _                  _                    _               _                        _     _                  _          _____ _     _             
 |  _ \     (_)    | |                (_)                  | |             (_)                      | |   | |                (_)        / ____| |   (_)            
 | |_) | ___ _  ___| |__   ___ _ __    _ ___    __ _    ___| | __ _ ___ ___ _  ___   _ __  _ __ ___ | |__ | | ___ _ __ ___    _ _ __   | |    | |__  _ _ __   __ _ 
 |  _ < / _ \ |/ __| '_ \ / _ \ '_ \  | / __|  / _` |  / __| |/ _` / __/ __| |/ __| | '_ \| '__/ _ \| '_ \| |/ _ \ '_ ` _ \  | | '_ \  | |    | '_ \| | '_ \ / _` |
 | |_) |  __/ | (__| | | |  __/ | | | | \__ \ | (_| | | (__| | (_| \__ \__ \ | (__  | |_) | | | (_) | |_) | |  __/ | | | | | | | | | | | |____| | | | | | | | (_| |
 |____/ \___|_|\___|_| |_|\___|_| |_| |_|___/  \__,_|  \___|_|\__,_|___/___/_|\___| | .__/|_|  \___/|_.__/|_|\___|_| |_| |_| |_|_| |_|  \_____|_| |_|_|_| |_|\__,_|
                                                                                    | |                                                                            
                                                                                    |_|                                                                            
*/
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define debug(x) cerr << #x << " is " << x << "\n"
#define hehe ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define rep(i, a, b) for (int i = a; i <= b; i++)
#define repb(i, a, b) for (int i = b; i >= a; i--)
#define pii pair<int, int>
#define linebreak cout << "---------------------------------------------------------\n"
#define f first
#define s second
#define pb push_back
// good luck
const int MS = 1e6+5;
int n, a[MS], preorder[MS], end1[MS], cnt = 0, sum[MS], sumn[MS];
vector<int> adj[MS];
int c2(int x) {return x*(x-1)/2;}
void init(int x, int par) {
	cnt++;
	sum[x] = a[x];
	sumn[x] = 0;
	preorder[x] = cnt;
	for (auto v : adj[x]) {
		if (v == par) continue;
		init(v, x);
		sum[x] += sum[v];
		sumn[x] += c2(sum[v]);
	}
	end1[x] = cnt;
}


int32_t main() {
	hehe
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 0; i < n-1; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	init(1, -1);
	pair<pii, int> ans = {{3e18, 3e18}, 3e18};
	for (int i = 1; i <= n; i++) {
		ans = min(ans, {{(sumn[i]+c2(a[i])+c2(sum[1]-sum[i])), a[i]}, i});
	}
	cout << ans.s << '\n' << ans.f.f;
}
