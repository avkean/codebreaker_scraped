#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
#define all(x) (x).begin(),(x).end()

vector<int>adjlist[100001];
int pos[100001];
int cur=1;
int fw[100001];
int fw2[100001];
multiset<pair<int,int>>range[100001];
int ranges[100001];
int n,q;

void update(int x, int y, int v) {
	for (int tx = x; tx <= n; tx += tx & (-tx)) {
		fw[tx] += v;
		fw2[tx] -= v * (x - 1);
	}
	for (int ty = y; ty <= n; ty += ty & (-ty)) {
		fw[ty] -= v;
		fw2[ty] += v * y;
	}
}

int sum(int x) {
	int res = 0;
	for (int tx = x; tx > 0; tx -= tx & (-tx)) {
		res += fw[tx] * x + fw2[tx];
	}
	return res;
}

void dfs(int x,int p){
	pos[x]=ranges[x]=cur;
	cur++;
	for(int i:adjlist[x]){
		if(i==p)continue;
		dfs(i,x);
		ranges[x]=ranges[i];
	}
}

int32_t main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin>>n>>q;
	for(int i=1;i<n;i++){
		int a,b;cin>>a>>b;
		adjlist[a].pb(b);
		adjlist[b].pb(a);
	}
	dfs(1,-1);
	while(q--){
		int type;cin>>type;
		if(type==1){
			int x,c;cin>>x>>c;
			auto hi=range[c].lower_bound(make_pair(pos[x],0));
			vector<pair<int,int>>del;
			if(hi!=range[c].begin()){
				auto pr=prev(hi);
				if(pr->second>=pos[x])continue;
			}
			while(hi!=range[c].end()){
				pair<int,int>g=*hi;
				if(g.first>ranges[x])break;
				update(g.first,g.second,-1);
				del.pb(g);
				hi++;
			}
			for(auto ga:del)range[c].erase(range[c].find(ga));
			range[c].insert(make_pair(pos[x],ranges[x]));
			update(pos[x],ranges[x],1);
		}else{
			int x;cin>>x;
			cout<<sum(ranges[x])-sum(pos[x]-1)<<'\n';
		}
	}
}

