#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> adj[2][300005];
int sz[2][300005];
int dfssize(int o, int x, int p){
	int ret=1;
	for(int i:adj[o][x]){
		if(i==p) continue;
		ret+=dfssize(o,i,x);
	}
	return sz[o][x]=ret;
}
vector<int> cen[2];
void findcent(int o, int x, int p, int tsz){
	for(int i:adj[o][x]){
		if(i==p) continue;
		if(sz[o][i]*2>tsz){
			findcent(o,i,x,tsz);
			return;
		}
		else if(sz[o][i]*2==tsz){
			findcent(o,i,x,tsz);
		}
	}
	cen[o].push_back(x);
	return;
}
mt19937_64 rng(99999);
unsigned long long nom[300005];
unsigned long long hsh(int o, int x, int p, int d){
	unsigned long long ret=0;
	for(int i:adj[o][x]){
		if(i==p) continue;
		ret+=hsh(o,i,x,d+1);
	}
	ret^=nom[d];
	return ret;
}
int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for(int i=0; i<n-1; i++){
		int a,b;
		cin >> a >> b;
		adj[0][a].push_back(b);
		adj[0][b].push_back(a);
	}
	for(int i=0; i<n-1; i++){
		int a,b;
		cin >> a >> b;
		adj[1][a].push_back(b);
		adj[1][b].push_back(a);
	}
	for(int i=0; i<n+5; i++) nom[i]=rng();
	findcent(0,1,-1,dfssize(0,1,-1));
	findcent(1,1,-1,dfssize(1,1,-1));
	vector<unsigned long long> yey[2];
	for(int i=0; i<2; i++){
		for(int j:cen[i]) yey[i].push_back(hsh(i,j,-1,0));
	}
	for(int i:yey[0]){
		for(int j:yey[1]){
			if(i==j){
				cout << "Yes";
				return 0;
			}
		}
	}
	cout << "No";
}
