#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

signed main() {
	int n,m; cin>>n>>m;
	vector<int> adj[n];
	for(int i=0;i<m;i++) {
		int a,b; cin>>a>>b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	
	int k; cin>>k;
	vector<long double> exp; exp.assign(n,0);
	for(int i=0;i<k;i++) {
		int a,b; cin>>a>>b;
		vector<pii> d1; d1.assign(n,{-1,-1});
		vector<pii> d2; d2.assign(n,{-1,-1});
		
		queue<int> q; 
		q.push(a);
		d1[a] = {0,1};
		while(!q.empty()) {
			int x = q.front(); q.pop();
			for(int i: adj[x]) {
				if(d1[i].first==-1) {
					d1[i] = {d1[x].first+1,d1[x].second};
					q.push(i);
				}
				else if(d1[i].first==d1[x].first+1) {
					d1[i] = {d1[i].first,d1[i].second+d1[x].second};
				}
			}
		}
		while(!q.empty())q.pop();
		q.push(b);
		d2[b] = {0,1};
		while(!q.empty()) {
			int x = q.front(); q.pop();
			for(int i: adj[x]) {
				if(d2[i].first==-1) {
					d2[i] = {d2[x].first+1,d2[x].second};
					q.push(i);
				}
				else if(d2[i].first==d2[x].first+1) {
					d2[i] = {d2[i].first,d2[i].second+d2[x].second};
				}
			}
		}
		
		for(int j=0;j<n;j++) {
			if(d1[j].first+d2[j].first==d1[b].first) {
				exp[j]+=((long double)d1[j].second*d2[j].second)/d1[b].second;
			}
		}
	}

	//for(int i=0;i<n;i++) cout<<exp[i]<<" ";
	cout<<max_element(exp.begin(),exp.end())-exp.begin();
}
