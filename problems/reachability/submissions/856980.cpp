// scc code copied from cp-algorithms

#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;

vector<bool> visited; // keeps track of which vertices are already visited

// runs depth first search starting at vertex v.
// each visited vertex is appended to the output vector when dfs leaves it.
void dfs(int v, vector<vector<int>> const& adj, vector<int> &output) {
    visited[v] = true;
    for (auto u : adj[v])
        if (!visited[u])
            dfs(u, adj, output);
    output.push_back(v);
}

void scc(vector<vector<int>> const& adj,
                                  vector<vector<int>> &components,
                                  vector<vector<int>> &adj_cond) {
    int n = adj.size();
    components.clear(), adj_cond.clear();

    vector<int> order; // will be a sorted list of G's vertices by exit time

    visited.assign(n, false);

    // first series of depth first searches
    for (int i = 0; i < n; i++)
        if (!visited[i])
            dfs(i, adj, order);

    // create adjacency list of G^T
    vector<vector<int>> adj_rev(n);
    for (int v = 0; v < n; v++)
        for (int u : adj[v])
            adj_rev[u].push_back(v);

    visited.assign(n, false);
    reverse(order.begin(), order.end());

    vector<int> roots(n, 0); // gives the root vertex of a vertex's SCC

    // second series of depth first searches
    for (auto v : order)
        if (!visited[v]) {
            vector<int> component;
            dfs(v, adj_rev, component);
            components.push_back(component);
            int root = *component.begin();
            for (auto u : component)
                roots[u] = root;
        }

    // add edges to condensation graph
    adj_cond.assign(n, {});
    for (int v = 0; v < n; v++)
        for (auto u : adj[v])
            if (roots[v] != roots[u])
                adj_cond[roots[v]].push_back(roots[u]);
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	
	
	int n,m,q; cin>>n>>m>>q;
	vector<vector<int>> adj(n);
	vector<vector<int>> components, adj_cond(n);
	
	for(int i=0;i<m;i++) {
		int a,b; cin>>a>>b; a--; b--;
		adj[a].push_back(b);
	}
	
	scc(adj, components, adj_cond);
	vector<int> root(n);
	for(vector<int> c: components) {
		if(c.size()==0)continue;
		for(int x: c) {
			root[x] = c[0];
		}
	}

	vector<bitset<50000>> reachable(n);
	for(int i=0;i<n;i++) reachable[i].reset();
	for(int i=0;i<(int)components.size();i++) {
		if(components[i].size()==0)continue;
		int x = components[i][0];
		reachable[x].set(x,1);
		for(int nxt: adj_cond[x]) {
			reachable[nxt] |= reachable[x];
		}
	}
	
	/*for(int i=0;i<n;i++) {
		for(int j=0;j<n;j++) cout<<reachable[i][j];
		cout<<"\n";
	}*/
	
	for(int i=0;i<q;i++) {
		int a,b; cin>>a>>b; a--; b--;
		if(reachable[root[b]][root[a]]) {
			cout<<"YES\n";
		}
		else cout<<"NO\n";
	}
    return 0;
}
