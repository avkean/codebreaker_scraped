#include <bits/stdc++.h>
using namespace std;
#define int long long 

signed main(void){
	int n,d,last,b,a,first;
	cin>>n>>d;
	vector<set<int>> adjr(n+1);
	for (int i=0;i<d;i++){
		cin>>a>>last;
		first=last;
		for (int j=1;j<a;j++){
			cin>>b;
			adjr[b].insert(last);
			last=b;
		}
		adjr[first].insert(last);
	}
	bool visit [n+1], visited[n+1];
	for (int i=0;i<=n;i++) visited[i]=visit[i]=0;
	visit[n]=1;
	function <void(int)> dfs = [&](int node){
		visited[node]=1;
		for (auto&num:adjr[node]){
			if (adjr[num].find(node)!=adjr[num].end()){
				continue;
			}
			visit[num]=1;
			if (!visited[num]) dfs(num);
		}
		return;
	};
	dfs(n);
	for (int i=1;i<=n;i++){
		cout << visit[i] << ' ';
	}
}