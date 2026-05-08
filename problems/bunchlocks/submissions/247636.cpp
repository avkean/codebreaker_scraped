#include <bits/stdc++.h>
using namespace std;
vector<int> adj[1000005];
int v[1000005];
void dfs(int x){
	if(v[x]) return;
	v[x]=1;
	for(int i:adj[x]) dfs(i);
}
int par[1000005];
int find(int x){
	if(par[x]==x) return x;
	return par[x]=find(par[x]);
}
void merge(int x, int y){
	x=find(x);
	y=find(y);
	par[x]=y;
}
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	for(int i=0; i<1000005; i++) par[i]=i;
	int n,m;
	cin >> n >> m;
	int key[n],lock[m],locked[n],cor[n];
	memset(locked,0,sizeof(locked));
	for(int i=0; i<n; i++){
		cin >> key[i];
	}
	for(int j=0; j<m; j++){
		cin >> lock[j];
		locked[lock[j]]=1;
		cor[lock[j]]=j;
	}
	for(int i=0; i<n; i++){
		if(key[i]==-1) continue;
		adj[i].push_back(lock[key[i]]);
		merge(lock[key[i]],i);
	}
	for(int i=0; i<n; i++){
		if(!locked[i]) dfs(i);
	}
	int ans=0;
	vector<int> ret;
	for(int i=0; i<n; i++){
		if(locked[i]&&!v[i]){
			if(v[find(i)]) continue;
			ans++;
			v[find(i)]=1;
			ret.push_back(cor[find(i)]);
		}
	}
	cout << ans << '\n';
	sort(ret.begin(),ret.end());
	for(int i:ret) cout << i << ' ';
	return 0;
}
