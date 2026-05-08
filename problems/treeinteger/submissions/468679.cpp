#include <bits/stdc++.h>
using namespace std;
vector<int> adj[100005];
int val[100005];
pair<int,int> pos[100005];
bool can=true;
void dfs1(int x, int p){
	if(val[x]!=-1) pos[x]={val[x],val[x]};
	else pos[x]={-1e8,1e8};
	for(int i:adj[x]){
		if(i==p) continue;
		dfs1(i,x);
		pair<int,int> np={pos[i].first-1,pos[i].second+1};
		if(pos[x].first!=-100000000&&pos[i].first!=-100000000&&abs(np.second%2)!=abs(pos[x].second%2)) can=false;
		pos[x].first=max(pos[x].first,np.first);
		pos[x].second=min(pos[x].second,np.second);
	}
	if(pos[x].first>pos[x].second) can=false;
}
void cons(int x, int p){
	if(val[x]==-1) val[x]=pos[x].second;
	for(int i:adj[x]){
		if(i==p) continue;
		pos[i].first=max(pos[i].first,val[x]-1);
		pos[i].second=min(pos[i].second,val[x]+1);
		cons(i,x);
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n-1; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	memset(val,-1,sizeof(val));
	int k;
	cin >> k;
	for(int i=0; i<k; i++){
		int a,b;
		cin >> a >> b;
		val[a]=b;
	}
	dfs1(1,-1);
	if(!can){
		cout << "No";
		return 0;
	}
	cout << "Yes\n";
	cons(1,-1);
	for(int i=1; i<=n; i++) cout << val[i] << '\n';
}
