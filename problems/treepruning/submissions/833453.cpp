#include<bits/stdc++.h>
using namespace std;

int N,K;
vector<vector<int>> adj;
int main(){
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	cin >> N >> K;
	adj.resize(N);
	vector<int> deg(N,0);
	
	for (int i=1;i<N;i++){
		int u,v;
		cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
		deg[v]++,deg[u]++;
	}
	
	queue<int> q;
	for (int i=0;i<N;i++){
		if (deg[i] <= 1){
			q.push(i);
			deg[i] = -1;
		}
	}
	
	for (int i=1;i<K;i++){
		int sz = q.size();
		while (sz--){
			int cur = q.front();
			q.pop();
			
			for (int nb : adj[cur]){
				//if (deg[nb] < 0) continue;
				if (deg[nb] == 2){
					q.push(nb);
					deg[nb] = -1;
				}
				deg[nb]--;
			}
		}
	}
	
	int ans = 0;
	for (int i = 0;i<N;i++){
		if (deg[i] > 0) ans++;
	}
	cout << ans;
				
	return 0;
}
