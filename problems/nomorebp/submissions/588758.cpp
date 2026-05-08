#include <bits/stdc++.h>
using namespace std;
int mx=0, farthest=-1, dist=-1;
std::vector <int> color(200005);
std::vector <vector<int>> adj(200005);

void dfs(int node, int parent, int cnt, int currColor){
	if(currColor+color[node]==3) cnt++;
	mx=max(mx, cnt);
	if(mx==cnt) farthest=node, dist=cnt;
	
	for(auto v:adj[node]){
		if(v==parent) continue;
		if(color[node])dfs(v, node, cnt, color[node]);
		else dfs(v, node, cnt, currColor);
	}
}

int main(){
	int n;
	std::cin >> n;
	for(int i=1; i<=n; i++){
		std::cin >> color[i];
	}
	
	for(int i=0; i<n-1; i++){
		int a, b;
		std::cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	
	dfs(1, -1, 1, color[1]);
	mx=0, dfs(farthest, -1, 1, color[farthest]);
	std::cout << dist/2+1;
}
