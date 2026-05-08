#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define MAX_N 500005

ll n;
vector <ll> adjList[MAX_N];
ll kpar[MAX_N][30];
ll depth[MAX_N];

void dfs(ll node, ll par){
  depth[node] = depth[par]+1;
  //compute kpar array for current node
  kpar[node][0] = par;
  for (ll i = 1; i < 30; ++i){
    kpar[node][i] = kpar[kpar[node][i-1]][i-1];
  }
  for (ll adj : adjList[node]){
    if (adj == par) continue;
    dfs(adj, node);
  }
}

ll kthPar(ll node, ll k){
  for (ll i = 0; i < 30; ++i){
    if (k & (1LL << i)) node = kpar[node][i];
  }
  return node;
}

ll lca(ll a, ll b){
  //assume a is deeper than b
  if (depth[a] < depth[b]) swap(a, b);
  //bring them up to the same height
  a = kthPar(a, depth[a] - depth[b]);
  if (a == b) return a;
  for (ll i = 29; i >= 0; --i){
    if (kpar[a][i] != kpar[b][i]){
      a = kpar[a][i]; b = kpar[b][i];
    }
  }
  return kpar[a][0];
}

int main(){
  ll q;
	cin >> n >> q;
	
	for (ll i = 0; i < n-1; ++i){
	  ll a, b;
	  cin >> a >> b;
	  adjList[a].push_back(b);
	  adjList[b].push_back(a);
	}
	
	memset(kpar, 0, sizeof(kpar));
	
	depth[0] = 0;
	dfs(1, 0); //root the tree at 1 and calculate kpar array
	
	while (q--){
	  ll a, b, m;
	  cin >> a >> b >> m;
	  
	  ll kys = lca(a, b);
	  ll wocao = lca(a, m);
	  ll kuso = lca(b, m);
	  
	  cout << (kys ^ wocao ^ kuso) << "\n";
	}
}