#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin >> n >> m;
    vector<int> adj[n];
    int got[n];
    memset(got,0,sizeof(got));
    for(int i=0; i<m; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
		got[a]++; got[b]++;
	}
	queue<int> die;
	int ans=0;
	for(int i=0; i<n; i++) if(got[i]==1) die.push(i);
	while(!die.empty()){
		int x=die.front();
		die.pop();
		if(got[x]==0) continue;
		ans++;
		got[x]=0;
		for(int i:adj[x]){
			if(got[i]!=0){
				got[i]--;
				if(got[i]==1) die.push(i);
				break;
			}
		}
	}
	for(int i=0; i<n; i++) if(got[i]) ans++;
	cout << ans;
}
