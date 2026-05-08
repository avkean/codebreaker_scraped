#include <bits/stdc++.h>
using namespace std;

int main()
{
  int N, M, S;
  cin >> N >> M >> S;
  
  vector< vector<pair<int, int>> > adjl(N, vector<pair<int,int>>());
  
  int maxweight = 0;
  
  for (int i = 0; i < M; i ++)
  {
    int x, y, w;
    cin >> x >> y >> w;
    adjl[x].push_back(make_pair(y, w));
    adjl[y].push_back(make_pair(x, w));
    maxweight = max(w, maxweight);
  }
  
  /* First, we find the min of max edges along shortest paths ending at every node */
  vector<int> minmax_sp(N, 0);
  
  // pq stores pairs of distance and node
  priority_queue< pair<int,int>, vector<pair<int, int>>, greater<pair<int,int>> > pq;
  
  vector<int> dist(N, -1); // distance of each node from source
  
  pq.push(make_pair(0, S));
  dist[S] = 0;
  
  while (!pq.empty()) 
  {
    pair<int,int> c = pq.top();
    pq.pop();

    int current = c.second;
    
    if (c.first != dist[current]) continue;
    
    for (auto p : adjl[current])
    {
      int next = p.first;
      int w = p.second;
      
      if (dist[next] == -1 || dist[next] > c.first + w)
      {
        dist[next] = c.first + w;
        pq.push(make_pair(dist[next], next));
        minmax_sp[next] = max(w, minmax_sp[current]);
      }
      else if (dist[next] == c.first + w)
      {
        minmax_sp[next] = min(max(w, minmax_sp[current]), minmax_sp[next]);
      }
    }
  }
  
    /* Then, we find the min of max edges along any path ending at every node */
  vector<int> minmax_any(N, -1);
  
  pq.push(make_pair(0, S));
  minmax_any[S] = 0;
  
  while (!pq.empty()) 
  {
    pair<int,int> c = pq.top();
    pq.pop();

    int current = c.second;
    
    if (c.first != minmax_any[current]) continue;
    
    for (auto p : adjl[current])
    {
      int next = p.first;
      int w = p.second;
      
      if (minmax_any[next] == -1 || minmax_any[next] > max(c.first, w))
      {
        minmax_any[next] = max(c.first, w);
        pq.push(make_pair(minmax_any[next], next));
      }
    }
  }
  
  /* if the values of two min-max edges at a node match, 
     then this node satisfies our requirement, i.e. the min of max edge along 
     the shortest path is also the min of max edges along any path ending at that node
  */ 
  for(int i = 0; i < N; i ++)
  {
    if (i != S && minmax_any[i] == minmax_sp[i])
    {
      cout << i << " ";
    }
  }
}