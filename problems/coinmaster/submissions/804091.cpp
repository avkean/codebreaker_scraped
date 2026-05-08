#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = (ll)1e18;

struct Edge {
  int to;
  ll w;
};

struct HeapNode {
  ll delta;
  int to;
  HeapNode *l, *r;
  HeapNode(ll d, int t): delta(d), to(t), l(0), r(0) {}
};

int N, M, K;
vector<vector<Edge>> adj, radj;

void heapInsert(HeapNode* &root, HeapNode* node) {
  if (!root) {
    root = node;
    return;
  }
  HeapNode* newRoot = new HeapNode(root->delta, root->to);
  newRoot->l = root->l;
  newRoot->r = root->r;
  swap(newRoot->l, newRoot->r);
  if (newRoot->delta > node->delta) {
    swap(newRoot->delta, node->delta);
    swap(newRoot->to, node->to);
  }
  heapInsert(newRoot->r, node);
  root = newRoot;
}

vector<ll> dijkstra(int target, vector<int>& parent) {
  vector<ll> dist(N, INF);
  parent.assign(N, -1);
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
  dist[target] = 0;
  pq.push({0, target});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u]) continue;
    for (auto &e : radj[u]) {
      if (dist[e.to] > d + e.w) {
        dist[e.to] = d + e.w;
        parent[e.to] = u;
        pq.push({dist[e.to], e.to});
      }
    }
  }
  return dist;
}

void buildHeaps(int v, const vector<int>& parent, const vector<ll>& dist, vector<HeapNode*>& heap, const vector<vector<int>>& tree) {
  bool skippedTreeEdge = 0;
  for (auto &e : adj[v]) {
    if (dist[e.to] == INF) continue;
    ll delta = e.w + dist[e.to] - dist[v];
    if (!skippedTreeEdge && e.to == parent[v] && delta == 0) {
      skippedTreeEdge = 1;
      continue;
    }
    heapInsert(heap[v], new HeapNode(delta, e.to));
  }
  for (int u : tree[v]) {
    heap[u] = heap[v];
    buildHeaps(u, parent, dist, heap, tree);
  }
}

ll kthShortestPath(int start, const vector<ll>& dist, vector<HeapNode*>& heap) {
  priority_queue<pair<ll, HeapNode*>> pq;
  pq.push({-dist[start], new HeapNode(0, start)});
  ll answer = -1;
  for (int cnt = 0; cnt < K; ++cnt) {
    if (pq.empty()) return -1;
    auto [negLen, node] = pq.top();
    pq.pop();
    ll curLen = -negLen;
    answer = curLen;
    if (heap[node->to]) pq.push({-(curLen + heap[node->to]->delta), heap[node->to]});
    if (node->l) pq.push({-(curLen - node->delta + node->l->delta), node->l});
    if (node->r) pq.push({-(curLen - node->delta + node->r->delta), node->r});
  }
  return answer;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin >> N >> M >> K;
  adj.assign(N, {});
  radj.assign(N, {});
  for (int i = 0; i < M; ++i) {
    int a, b;
    ll w;
    cin >> a >> b >> w;
    --a; --b;
    adj[a].pb({b, w});
    radj[b].pb({a, w});
  }
  vector<int> parent;
  vector<ll> dist = dijkstra(N-1, parent);
  if (dist[0] == INF) {
    cout << -1;
    return 0;
  }
  vector<vector<int>> tree(N);
  for (int i = 0; i < N; ++i) {
    if (parent[i] != -1) tree[parent[i]].pb(i);
  }
  vector<HeapNode*> heap(N, 0);
  buildHeaps(N-1, parent, dist, heap, tree);
  cout << kthShortestPath(0, dist, heap);
}