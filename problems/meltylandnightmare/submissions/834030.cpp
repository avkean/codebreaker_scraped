#include <bits/stdc++.h>
#include <cmath>
using namespace std;
#define int long long
signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int n,m,a,b,e,s;
	cin>>n>>m;
    vector<pair<int,int>> adj[n+2];
    vector<int>v;
	for(int i=0;i<m;i++){
		cin>>a>>b>>e;
		adj[a].push_back({b,e});
		adj[b].push_back({a,e});
	}
    for(int i=1;i<=n;i++){
        s=0;
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
	    vector<int> dist(n+2, 9e11);
	    vector<int> visited(n+2, 0);
        dist[i] = 0;
	    pq.push({0, i});
	    while(!pq.empty()) {
		    int node = pq.top().second;
		    pq.pop();
		    if (visited[node]) continue;
		    visited[node] = true;	
		    for(auto &x:adj[node]) {
		    	int v = x.first;
			    int w = x.second;
		    	if(dist[v] > w+dist[node]) {
		    		dist[v] = w+dist[node];
		    		pq.push({dist[v], v});
			    }
	    	}
	    }
    	for(int j=1;j<=n;j++){
            s+=dist[j];
        }
        v.push_back(s);
    }
    sort(v.rbegin(),v.rend());
    cout<<v[0];
}