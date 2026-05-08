#include "bakshin.h"
#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define pb push_back
#define All(a) (a).begin(),(a).end()
#define Sz(a) ((int)(a).size())
#define pii pair<int,int>
#define f first
#define s second
#define INF (long long)(1e18)
#define int long long
typedef long long ll;
using namespace std;

struct StateEdge {
    int to;
    ll cost;
    bool is_travel;
};

pair<long long, vector<signed>> bakshin_path(signed N, vector<signed> U, vector<signed> V, vector<signed> P, vector<signed> T) {
    int m = Sz(U);
    vector<vector<int>> out_edges(N);
    
    // Create directed edges: id will be 2*i and 2*i + 1
    for(int i = 0; i < m; i++) {
        out_edges[U[i]].pb(2 * i);
        out_edges[V[i]].pb(2 * i + 1);
    }

    auto cmpP = [&](int a, int b) {
        int pa = P[a / 2];
        int pb = P[b / 2];
        if (pa != pb) return pa < pb;
        return a < b;
    };

    for(int i = 0; i < N; i++) {
        sort(All(out_edges[i]), cmpP);
    }

    int END = 2 * m;
    vector<vector<StateEdge>> new_graph(2 * m + 1);

    // 0-cost chain edges to allow transitioning to higher P edges at the same node
    for(int i = 0; i < N; i++) {
        for(size_t j = 0; j + 1 < out_edges[i].size(); j++) {
            new_graph[out_edges[i][j]].pb({out_edges[i][j+1], 0ll, false});
        }
    }

    // Traversal edges simulating actually crossing the road
    for(int e = 0; e < 2 * m; e++) {
        int edge_idx = e / 2;
        int u = (e % 2 == 0) ? U[edge_idx] : V[edge_idx];
        int v = (e % 2 == 0) ? V[edge_idx] : U[edge_idx];
        int p = P[edge_idx];
        ll t = T[edge_idx];

        if (v == N - 1) {
            // Reached destination
            new_graph[e].pb({END, t, true});
        } else {
            // Find the lowest P outgoing edge from destination v that is >= current p
            int l = 0, r = Sz(out_edges[v]) - 1;
            int best = -1;
            while(l <= r) {
                int mid = l + (r - l) / 2;
                int nxt_e = out_edges[v][mid];
                if (P[nxt_e / 2] >= p) {
                    best = nxt_e;
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
            if (best != -1) {
                new_graph[e].pb({best, t, true});
            }
        }
    }

    vector<ll> dist(2 * m + 1, INF);
    vector<int> prv_node(2 * m + 1, -1);
    vector<bool> prv_is_travel(2 * m + 1, false);

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

    // Start by entering the 0-cost chain of node 0 at its lowest P edge
    if (!out_edges[0].empty()) {
        dist[out_edges[0][0]] = 0;
        pq.push({0ll, out_edges[0][0]});
    }

    while(!pq.empty()){
        auto [d, curr] = pq.top();
        pq.pop();

        if (d > dist[curr]) continue;
        if (curr == END) break; 

        for(auto& edge : new_graph[curr]) {
            if (dist[edge.to] > d + edge.cost) {
                dist[edge.to] = d + edge.cost;
                prv_node[edge.to] = curr;
                prv_is_travel[edge.to] = edge.is_travel;
                pq.push({dist[edge.to], edge.to});
            }
        }
    }

    if (dist[END] == INF) return {0ll, vector<signed>()};

    vector<signed> path;
    int curr = END;
    while (curr != -1) {
        int p_node = prv_node[curr];
        if (p_node != -1 && prv_is_travel[curr]) {
            path.pb(p_node / 2);
        }
        curr = p_node;
    }
    reverse(All(path));

    return {dist[END], path};
}