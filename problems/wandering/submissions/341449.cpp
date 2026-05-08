#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
vector<int> adj[MAXN];
int ans[MAXN], larg[MAXN];
map<int, int> memo[MAXN];
int dp(int x, int p, int v){
	if (memo[x].count(v)) return memo[x][v];
	int res = 1;
	for (int nxt : adj[x]){
		if (nxt == p) continue;
		if (nxt <= v) res += dp(nxt, x, v);
	}
	return memo[x][v] = res;
}
void dfs(int x, int p){
	larg[x] = max(larg[p], p);
	if (x > larg[p]) ans[x] = ans[p] + dp(x, p, larg[x]);
	else ans[x] = ans[p] - dp(x, p, larg[p]) + dp(x, p, larg[x]);
	for (int nxt : adj[x]){
		if (nxt == p) continue;
		dfs(nxt, x);
	}
}
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int nums; cin >> nums;
	for (int i = 1; i < nums; i++){
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	for (int nxt : adj[1]) dfs(nxt, 1);
	for (int i = 2; i <= nums; i++) cout << ans[i] << ' ';
}