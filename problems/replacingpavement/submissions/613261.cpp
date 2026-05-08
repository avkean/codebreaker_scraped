#include <bits/stdc++.h>
using namespace std;
long long v;
vector<vector<pair<long long,long long>>> adjlist;
vector<long long> h;
vector<long long> out;
vector<long long> dist;
void dfs(long long u,long long p){
	for(auto x:adjlist[u]){
		if (x.first == p){
			continue;
		}
		h[x.first] = h[u] + 1;
		
		dfs(x.first,u);
	}
}

void dfs2(long long u,long long p){
	for(auto x : adjlist[u]){
		if (x.first == p){
			continue;
		}
		if (out[x.first] == 0 && h[x.first] == 1){
			dist[x.first] = x.second * 3;
		}
		else{
			dist[x.first] =  x.second * 2;
		}
		dfs2(x.first,u);
	}
}
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
	cin >> v;	
	adjlist.resize(v);
	out.resize(v,0);
	dist.resize(v);
	h.resize(v);
	if (v == 2){
		cout << -1;
		return 0;
	}
	for(int i=0;i<v-1;i++){
		long long a,b,c;cin >>a >> b >> c;
		a--;b--;
		adjlist[a].push_back({b,c});
		out[a] += 1;
	}
	dfs(0,-1);//calculate depth from root
	
	long long ans = LLONG_MAX;
	dfs2(0,-1);
	for(int i =1;i<v;i++){
		ans = min(ans,dist[i]);
	}
	cout << ans;
}
