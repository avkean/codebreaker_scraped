#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<vector<int>>adj1, adj2;
vector<int>dist;
int neighbour;
pair<int,int> furthest_node = {-1, 0};

void bfs(int node, vector<vector<int>>& adj){
  queue<int>q;
  furthest_node = {node, 0};
  dist.clear();
  dist.resize(adj.size(), -1);
  dist[node] = 0;
  q.push(node);
  while (!q.empty()){
    int current_node = q.front();
    q.pop();
    for (int i = 0; i < adj[current_node].size(); i++){
      neighbour = adj[current_node][i];
      if (dist[neighbour] == -1){
        //cout << neighbour << ' ';
        dist[neighbour] = dist[current_node] + 1;
        q.push(neighbour);
        if (dist[neighbour] > furthest_node.second){
          furthest_node.first = neighbour;
          furthest_node.second = dist[neighbour];
        }
      }
      
    }
    //cout << '\n';
  }
}

signed main() {
  ios::sync_with_stdio(0);
  cin.tie(0);
  int n, m;
  cin >> n;
  adj1.resize(n+5);
  int a, b;
  for (int i = 0 ; i < n-1; i++){
    cin >> a >> b;
    adj1[a].push_back(b);
    adj1[b].push_back(a);
  }
  cin >> m;
  adj2.resize(m+5);
  for (int i = 0 ; i < m-1; i++){
    cin >> a >> b;
    adj2[a].push_back(b);
    adj2[b].push_back(a);
  }
  bfs(1, adj1);
  bfs(furthest_node.first, adj1);
  int diametre1 = furthest_node.second;
  bfs(1, adj2);
  bfs(furthest_node.first, adj2);
  int diametre2 = furthest_node.second;
  //cout << diametre1 << ' ' << diametre2;
  int radius1 = diametre1/2 + diametre1%2, 
      radius2 = diametre2/2 + diametre2%2;

  int placeholder = max(diametre1, diametre2);
  cout << max(placeholder, radius1+radius2+1);
}