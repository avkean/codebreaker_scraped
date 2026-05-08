#include <bits/stdc++.h>
using namespace std;
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin >> n >> m;
    vector<int> adj[n+1];
    for(int i=0; i<m; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	int q;
	cin >> q;
	vector<pair<int,int> > yey[11][n+1];
	for(int i=0; i<q; i++){
		int a,b,c;
		cin >> a >> b >> c;
		yey[b][a].push_back({i,c});
	}
	pair<int,int> ans[n+1];
	for(int i=0; i<=n; i++) ans[i]={-1,0};
	for(int i=10; i>=0; i--){
		for(int j=1; j<=n; j++){
			if(yey[i][j].empty()) continue;
			sort(yey[i][j].begin(),yey[i][j].end());
			pair<int,int> x=yey[i][j].back();
			if(x.first<=ans[j].first) continue;
			ans[j]=x;
			if(i){
				for(int k:adj[j]) yey[i-1][k].push_back(x);
			}
		}
	}
	for(int i=1; i<=n; i++) cout << ans[i].second << '\n';
}
