/* 
this took me about 5 hours to debug
(we don't talk about how my algorithm 
was actually completely wrong)
*/

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define INF LLONG_MAX/20
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
	cin.tie(0);
    int n,m;cin>>n>>m;
    vector<pair<int,int>> adj[n];
    int dist[n]; for(int i=0;i<n;i++) dist[i] = INF;
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    for(int i=0;i<m;i++) {
		int a,b,w;cin>>a>>b>>w; a--; b--;
        adj[a].push_back(make_pair(b,w));
        adj[b].push_back(make_pair(a,w));
    }
    
    int s;cin>>s;
    bool marked[n]; memset(marked, false, sizeof(marked));
    int root;
    for(int i=0;i<s;i++) {
		int node;cin>>node; node--;
		if (i==0) root=node;
		marked[node]=true;		
	}	
	
	pq.push({0,root});
	dist[root]=0;
	
	while (!pq.empty()) {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        if (dist[node]<d)continue;
        else {
			for (pii neighbour: adj[node]) {
				int x = neighbour.first;
				int l = neighbour.second;
				if (dist[node] + l < dist[x]) {
				    dist[x] = dist[node] + l;
					pq.push({dist[x],x});
				}
			}
		}
    }
    
    int maxDist=0;
    for (int i=0;i<n;i++) {
		if (marked[i] && dist[i]>maxDist) {
			root=i;
			maxDist=dist[i];
		}
	}

	for(int i=0;i<n;i++) dist[i] = INF; 
	dist[root]=0;
	int mparent[n]; mparent[root]=root;
	int parent[n]; parent[root]=root;
	
	while (!pq.empty()) pq.pop();
	pq.push({0,root});
	
    while (!pq.empty()) {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        if (dist[node]<d)continue;
        else {
			for (pii neighbour: adj[node]) {
				int x = neighbour.first;
				int l = neighbour.second;
				if (dist[node] + l < dist[x]) {
				    dist[x] = dist[node] + l;
					pq.push({dist[x],x});
					if (marked[node]) {
						mparent[x]=node;
					}
					else {
						mparent[x]=mparent[node];
					}
					parent[x]=node;
				}
			}
		}
    }
    for (int i=0;i<n;i++) {
		for (pii edge: adj[i]) {
			int node=edge.first, x=i;
			if (dist[node] + edge.second == dist[x] && node != parent[x]) {
				//cout<<"case reached with edge "<<node<<" "<<x<<"\n";
				if (marked[node]) {
					mparent[x]=node;
					parent[x]=node;
				}
				else if (dist[mparent[node]] > dist[mparent[x]]) {
					mparent[x]=mparent[node];
					parent[x]=node;
				}
				break;
			}
		}
	}
    
    /*for (int i=0;i<n;i++) cout<<mparent[i]<<" ";
    cout<<endl;
    for (int i=0;i<n;i++) cout<<parent[i]<<" ";
    cout<<endl;
    for (int i=0;i<n;i++) cout<<dist[i]<<" ";
    cout<<endl;*/
    
	vector<int> path1;
	
	int node;
	maxDist=0;
    for (int i=0;i<n;i++) {
		if (marked[i] && dist[i]>maxDist) {
			node=i;
			maxDist=dist[i];
		}
	}

	path1.push_back(node);
	while (node!=root) {
		node=parent[node];
		path1.push_back(node);
	}
	
	cout<<path1.size()<<"\n";
	for (int x: path1) cout<<x+1<<" ";
}