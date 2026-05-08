#include <bits/stdc++.h>
using namespace std;
#define int long long
int ans[500005],v[200005];
vector<pair<int,int> > adj[200005],radj[200005];
vector<int> topo;
int net[200005];
void dfs0(int x){
	v[x]=1;
	for(pair<int,int> i:adj[x]){
		if(v[i.first]) continue;
		dfs0(i.first);
	}
	for(pair<int,int> i:radj[x]){
		if(v[i.first]) continue;
		dfs0(i.first);
	}
}
int dfs1(int x){
	v[x]=1;
	int ret=1;
	for(pair<int,int> i:adj[x]){
		if(v[i.first]) continue;
		ret+=dfs1(i.first);
	}
	return ret;
}
int dfs2(int x){
	v[x]=1;
	int ret=1;
	for(pair<int,int> i:radj[x]){
		if(v[i.first]) continue;
		ret+=dfs2(i.first);
	}
	return ret;
}
int dfs3(int x){
	v[x]=1;
	int ret=0;
	if(net[x]<0) ret-=net[x];
	for(pair<int,int> i:adj[x]){
		if(v[i.first]) continue;
		int kid=dfs3(i.first);
		ret+=kid;
		ans[i.second]+=kid;
	}
	return ret;
}
int dfs4(int x){
	v[x]=1;
	int ret=0;
	if(net[x]>0) ret+=net[x];
	for(pair<int,int> i:radj[x]){
		if(v[i.first]) continue;
		int kid=dfs4(i.first);
		ret+=kid;
		ans[i.second]+=kid;
	}
	return ret;
}
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin >> n >> m;
    for(int i=0; i<m; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back({b,i});
		radj[b].push_back({a,i});
		net[a]--;
		net[b]++;
		ans[i]=1;
	}
	vector<int> conn;
	for(int i=1; i<=n; i++){
		if(!v[i]){
			conn.push_back(i);
			dfs0(i);
		}
	}
	for(int i=1; i<=n; i++) v[i]=0;
	int a=0;
	for(int i:conn) a+=dfs1(i);
	for(int i=1; i<=n; i++) v[i]=0;
	int b=0;
	for(int i:conn) b+=dfs2(i);
	if(a!=n||b!=n){
		cout << "NO";
		return 0;
	}
	//is scc
	for(int i=1; i<=n; i++) v[i]=0;
	for(int i:conn) dfs3(i);
	for(int i=1; i<=n; i++) v[i]=0;
	for(int i:conn) dfs4(i);
	cout << "YES\n";
	for(int i=0; i<m; i++) assert(ans[i]<1e9),cout << ans[i] << ' ';
}
