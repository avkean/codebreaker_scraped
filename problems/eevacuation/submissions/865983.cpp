#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,m,a,b;
vector<vector<int>> adj(1000005);
int visited [1000005]; //okay ik supposed to be bool but idc
int depth[1000005];
	
void dfs(int idx) {
	if (visited[idx]) return;
	int Depth=0;
    for (auto&num:adj[idx]){
        dfs(num);
        Depth=max(Depth,depth[num]);
    }
    depth[idx]=Depth+1;
    visited[idx]=1;
    return;
}

signed main(void){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	memset(depth,0,sizeof(depth));
	memset(visited,0,sizeof(depth));
	cin>>n>>m;
	for (int i=0;i<m;i++){
		cin>>a>>b;
		adj[a].push_back(b); //from a to b, a=0. b watch a (decendent)
	}
	for (int i=1;i<=n;i++){
		if (!visited[i]){
			dfs(i);
		}
	}
	for (int i=1;i<=n;i++){
		cout << depth[i]-1 << ' ';
	}
}
