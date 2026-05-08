#include <bits/stdc++.h>
using namespace std;
vector<int> adj[100005];
int v[100005],pai[100005];
int odd=false;
long long sz=0;
void dfs(int x, int p){
	pai[x]=p;
	v[x]=1;
	sz++;
	for(int i:adj[x]){
		if(v[i]){
			if(pai[i]!=(p^1)) odd=true;
		}
		else dfs(i,p^1);
	}
}
int32_t main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n,m;
    cin >> n >> m;
    for(int i=0; i<m; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	long long ans=0,esz=0,osz=0,one=0;
	for(int i=1; i<=n; i++){
		if(!v[i]){
			odd=false;
			sz=0;
			dfs(i,0);
			ans++;
			if(sz==1) one++;
			else if(!odd) ans++, esz++;
			else osz++;
		}
	}
	ans+=one*(one-1ll)+2ll*one*(n-one);
	ans+=esz*((esz-1ll)*2ll+osz*2ll);
	ans+=osz*(osz-1ll);
	cout << ans;
    return 0;
}
