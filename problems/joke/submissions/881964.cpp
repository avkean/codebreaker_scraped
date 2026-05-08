#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main(){
	ios::sync_with_stdio(false); cin.tie(nullptr);
	
	int n,m,q,temp;
	cin>>n>>m>>q;
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> thing;
	for (int i = 0; i < n; ++i){
		cin>>temp;
		if (temp == 1) thing.push(make_pair(0,i));
	}
	vector<vector<int>> f;
	f.resize(n);
	int x,y;
	for (int i = 0; i < m; ++i){
		cin>>x>>y;
		--x, --y;
		f[x].push_back(y);
		f[y].push_back(x);
	}
	int a,b,t;
	for (int i = 0; i < q; ++i){
		cin>>a>>b>>t;
		--b;
		thing.push(make_pair(t,b));
	}
	int heard[n]; memset(heard,-1,sizeof(heard));
	while (!thing.empty()){
		auto p = thing.top(); thing.pop();
		int t = p.first,j = p.second;
		if (heard[j] != -1) continue;
		heard[j] = t;
		for (int i:f[j]){
			if (heard[i] == -1) thing.push(make_pair(t+1,i));
		}
	}
	for (int i:heard) cout<<i<<" ";
	
	return 0;
}
