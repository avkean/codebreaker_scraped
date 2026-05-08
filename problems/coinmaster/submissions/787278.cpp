#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
    
#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INF = 1e18;
int n, m, k;
vector<pll> adj[200005];
vector<pll> radj[200005];
struct HeapNode{
    ll delta;
    int to;
    HeapNode *l, *r;
    HeapNode(ll d, int t) : delta(d), to(t), l(nullptr), r(nullptr) {}
};
void insertHeap(HeapNode* &root, HeapNode* t){
    if (!root){ root = t; return; }
    HeapNode* newRoot = new HeapNode(root->delta, root->to);
    newRoot->l = root->l;
    newRoot->r = root->r;
    swap(newRoot->l, newRoot->r);
    if (newRoot->delta > t->delta){
        swap(newRoot->delta, t->delta);
        swap(newRoot->to, t->to);
    }
    insertHeap(newRoot->r, t);
    root = newRoot;
}
pair<vector<ll>, vector<int>> dijkstra(int t){
    vector<ll> dist(n, INF);
    vector<int> parent(n, -1);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[t] = 0;
    pq.push({0, t});
    while (!pq.empty()){
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : radj[u]){
            if (dist[v] > d+w){
                dist[v] = d+w; parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, parent};
}
void buildHeaps(int v, const vector<int>& parent, const vector<ll>& dist,
                vector<HeapNode*>& heap, vector<vector<int>>& children){
    bool skipped = false;
    for (auto [u, w] : adj[v]){
        if (dist[u] == INF) continue;
        ll delta = w+dist[u]-dist[v];
        if (!skipped && u == parent[v] && delta == 0){
            skipped = true;
            continue;
        }
        insertHeap(heap[v], new HeapNode(delta, u));
    }
    for (int u : children[v]){
        heap[u] = heap[v];
        buildHeaps(u, parent, dist, heap, children);
    }
}
vector<ll> k_shortest(int s, const vector<ll>& dist, vector<HeapNode*>& heap){
    vector<ll> result;
    priority_queue<pair<ll, HeapNode*>> pq;
    pq.push({-dist[s], new HeapNode(0, s)});
    while (!pq.empty() && (int)result.size() < k){
        auto [neg_d, h] = pq.top();
        pq.pop();
        ll cur_len = -neg_d;
        result.push_back(cur_len);
        if (heap[h->to]) pq.push({-(cur_len + heap[h->to]->delta), heap[h->to]});
        if (h->l) pq.push({-(cur_len - h->delta + h->l->delta), h->l});
        if (h->r) pq.push({-(cur_len - h->delta + h->r->delta), h->r});
    }
    while ((int)result.size() < k) result.push_back(-1);
    return result;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    cin >> n >> m >> k;
    for (int i=0; i<m; i++){
        ll a, b, w; cin >> a >> b >> w; a--; b--;
        adj[a].push_back({b, w});
        radj[b].push_back({a, w});
    }
    int s = 0, t = n-1;
    
    auto [dist, parent] = dijkstra(t);
    
    if (dist[s] == INF){
        cout << -1 << "\n";
        return 0;
    }
    
    vector<vector<int>> children(n);
    for (int i=0; i<n; i++){
        if (parent[i] != -1) children[parent[i]].push_back(i);
    }
    
    vector<HeapNode*> heap(n, nullptr);
    buildHeaps(t, parent, dist, heap, children);
    
    auto paths = k_shortest(s, dist, heap);
    cout << paths[k-1] << "\n";
    
    return 0;
}