#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pll pair<ll,ll>
#include"dreaming.h"

ll ans, x, y;
vector<vector<pll>> adj;
vector<bool> vis, vis2;
vector<pll> parent;

void dfs(ll node, ll width){
  vis[node] = true;
  for (auto [neigh, val] : adj[node]){
    if (vis[neigh]) continue;
    dfs(neigh, width + val);
  }
  if (ans < width){ x = node; ans = width;}
}

void dfs2(ll node, ll width){
  vis2[node] = true;
  for (auto [neigh, val] : adj[node]){
    if (vis2[neigh]) continue;
    parent[neigh] = {node, val};
    dfs2(neigh, width + val);
  }
  if (ans < width){ y = node; ans = width;}
}


int travelTime(int N,int M,int L,int A[],int B[],int T[]){
  vis.assign(N,false);
  vis2.assign(N,false);
  adj.resize(N);
  parent.assign(N, {-1,-1});
  vector<pll> centre;
  for (ll i = 0 ; i < M; i++){
    adj[A[i]].push_back({B[i], T[i]});
    adj[B[i]].push_back({A[i], T[i]});
  }
  
  for (ll i =0; i < N; i++){
    if (vis[i])continue;
    
    ans = 0;x = i;
    dfs(i, 0);
    
    y = x; ans = 0;
    dfs2(x, 0);

    //cout << x << " "<< y << endl;
    ll left = ans, right = 0, best = ans, ctr = y;
    if (x == y){centre.push_back({0,x}); continue;}
    while (y != x){
      right += parent[y].second;
      left -= parent[y].second;
      y = parent[y].first;
      if (best >= max(right, left)){
        best = max(right, left);
        ctr = y;
      }
    }
    centre.push_back({best,ctr});
  
  }
  
  //for (auto x: centre) cout << x << endl;
  sort(centre.begin(), centre.end(), greater<pll>());
  for (ll i = 1; i < centre.size(); i++){
    adj[centre[0].second].push_back({centre[i].second, L});
    adj[centre[i].second].push_back({centre[0].second, L});
  }
  x = centre[0].second; ans = 0;
  fill(vis.begin(), vis.end(), false);
  dfs(centre[0].second, 0);   

  ans = 0;
  fill(vis.begin(), vis.end(), false);
  dfs(x, 0);
  return (int) ans;
}