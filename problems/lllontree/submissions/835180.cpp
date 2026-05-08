#include<bits/stdc++.h>
using namespace std;
int N;
vector<vector<int>> adj;
vector<int> seq;
vector<int> ans;
vector<int> v;

void dfs(int node, int parent){
	int old = 0;
	int case1 = 0;
	auto it = lower_bound(seq.begin(), seq.end(), v[node]); // find the smallest number curr_val can replace
	int pos = it - seq.begin();
	
	if (it == seq.end()){ // Case 1: current val > largest val of sequence => add curr_val to the back
		seq.push_back(v[node]);
		case1 = 1;
	} else { // Case 2: change a suitable value from the sequence with this current val to update
		old = seq[pos];
		seq[pos] = v[node];
	}
	
	ans[node] = seq.size();
	
	for(auto nb : adj[node]){
		if(nb == parent){
			continue;
		}
		dfs(nb, node);
	}
	
	if (case1){
		seq.pop_back();
	} else {
		seq[pos] = old;
	}
}

int main(){
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	cin >> N;
	v.resize(N+5);
	adj.resize(N+5);
	ans.resize(N+5);
	
	for (int i=1;i<=N;i++){
		cin >> v[i];
	}
	
	for (int i=1;i<N;i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	
	
	dfs(1,0); // Assume 0 is a virtual parent of all nodes (including 1);
	
	for (int i=1;i<=N;i++){
		cout << ans[i] << "\n";
	}
	return 0;
}

