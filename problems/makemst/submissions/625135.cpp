#include <bits/stdc++.h>
using namespace std;
#define int long long
int ans=0;

std::vector<int> adj[500005];
std::vector <int> preorder(500005), arr(500005, 0), depth(500005, 0);             
std::vector <vector<int>> twok(500005, vector <int> (20, -1));  
int cnt=-1;

void init(int node, int par){
	int res=LLONG_MAX/2;
	twok[node][0]=par;
	for(int i=1; i<20; i++){//check all ancestor from far to near
		if(twok[node][i-1]!=-1){
			twok[node][i]=twok[twok[node][i-1]][i-1];
			res=min(res, arr[twok[node][i]] + i*(arr[twok[node][i]]));
		}
	}
	if(node!=par){
		res=min(res, arr[twok[node][0]]);
		ans+=res+arr[node];
		//std::cout << arr[node] << " " << par << "]]\n";
	}
	for(auto v: adj[node]){
		if(v!=par){
			init(v, node);
		}
	}
}


int32_t main(){
	int n, root, mn=LLONG_MAX/2;
	std::cin >> n;
	for(int i=1; i<=n; i++){
		std::cin >> arr[i];
		if(arr[i]<mn){
			mn=arr[i];
			root=i;
		}
	}
	
	for(int i=1; i<=n-1; i++){
		int a, b;
		std::cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	init(root, root);
	std::cout << ans;
}
