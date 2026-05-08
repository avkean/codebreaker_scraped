#include <bits/stdc++.h>
using namespace std;
#define int long long

/*
  Rerooting DP.
  
  For each node u, we need to consider ALL its neighbors (not just children in
  some rooting) as potential side excursions or main path extensions.
  
  Phase 1: Root at node 1, compute side[u] and down[u] considering only children.
  Phase 2: Compute up[u] = the "side" and "down" values for the parent direction.
  
  Then for each node u, combine all neighbors' contributions.
  
  Let me define more carefully:
  
  For a rooted tree at node 1:
  - side_down[u] = profit of subtree of u as side excursion (all edges cost k)
                 = a[u] + sum_{child c} max(0, side_down[c] - k)
  - For down[u], I need the best chain going down. 
  
  For rerooting, I need to compute for each node u and each neighbor v of u,
  the "side" value of v's component when u is removed. Then at node u, I have
  contributions from all directions and can find the best answer.
  
  Actually, let me think of it differently. 
  
  For each edge (u,v), define:
  - S(u,v) = side value of the component containing v when edge (u,v) is cut, 
             starting from v. I.e., if we root at u, S(u,v) = side_down[v].
  
  - D(u,v) = down value (best single chain from v going away from u).
  
  At each node u, the answer considering u as the "center" of the main path:
  
  For each neighbor v, the contribution as side excursion = max(0, S(u,v) - k).
  base = a[u] + sum of all side contributions.
  gain(v) = D(u,v) - max(0, S(u,v) - k)
  Take top 2 gains.
  
  For Phase 1 (rooted at 1): S(parent, child) = side_down[child], 
                              D(parent, child) = down_val[child].
  
  For Phase 2: We need S(child, parent) and D(child, parent).
  
  S(child, parent) = side value of parent's component excluding child.
  = a[parent] + sum_{neighbors w of parent, w != child} max(0, S(parent,w) - k)
  
  D(child, parent) = down value from parent going away from child.
  = a[parent] + sum_{neighbors w of parent, w != child} max(0, S(parent,w) - k)
    + max(0, best gain from promoting one such w)
  
  This requires "all-but-one" computations for each parent. Classic rerooting technique.
*/

const int MAXN = 100001;
int n, K;
vector<int> adj[MAXN];
int a[MAXN];

// Phase 1: rooted at 1
int par[MAXN];
vector<int> bfs_order;
int side_d[MAXN]; // side_down[u]: side value of subtree of u
int down_d[MAXN]; // down[u]: best single chain going down from u

void phase1() {
    // BFS to get order and parent
    vector<bool> vis(n + 1, false);
    queue<int> q;
    q.push(1); vis[1] = true; par[1] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        bfs_order.push_back(u);
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                par[v] = u;
                q.push(v);
            }
        }
    }
    
    // Process in reverse BFS order
    for (int i = (int)bfs_order.size() - 1; i >= 0; i--) {
        int u = bfs_order[i];
        int base = a[u];
        int best1 = 0;
        for (int c : adj[u]) {
            if (c == par[u]) continue;
            int sc = max(0LL, side_d[c] - K);
            base += sc;
            int gain = down_d[c] - sc;
            if (gain > best1) best1 = gain;
        }
        side_d[u] = base;
        down_d[u] = base + best1;
    }
}

// Phase 2: compute S_up[u] = S(u, par[u]) for the "upward" direction
// and D_up[u] = D(u, par[u])
// Actually we need S(child, parent) and D(child, parent).
// S_up[child] = S(child, parent) = side value of parent's component minus child's subtree.
// D_up[child] = D(child, parent) = down value from parent away from child.

int S_up[MAXN]; // S_up[u]: side value looking UP from u (toward parent and beyond)
int D_up[MAXN]; // D_up[u]: down value looking UP from u

int ans;

void phase2_and_answer() {
    // Process in BFS order (top-down)
    S_up[1] = 0; // no parent for root
    D_up[1] = 0;
    
    for (int u : bfs_order) {
        // Compute answer at u using all neighbors
        // Neighbors: children (use side_d[c], down_d[c]) and parent (use S_up[u], D_up[u])
        
        // First, gather all (S, D) pairs for each direction from u
        // For child c: S = side_d[c], D = down_d[c]
        // For parent: S = S_up[u], D = D_up[u]  (only if u != root)
        
        int base = a[u];
        vector<pair<int,int>> contribs; // (side_contrib, gain)
        
        // Parent direction
        if (u != 1) {
            int sc = max(0LL, S_up[u] - K);
            base += sc;
            int gain = D_up[u] - sc;
            contribs.push_back({sc, gain});
        }
        
        // Children
        for (int c : adj[u]) {
            if (c == par[u]) continue;
            int sc = max(0LL, side_d[c] - K);
            base += sc;
            int gain = down_d[c] - sc;
            contribs.push_back({sc, gain});
        }
        
        // Top 2 gains
        int best1 = 0, best2 = 0;
        for (auto& [sc, g] : contribs) {
            if (g > best1) { best2 = best1; best1 = g; }
            else if (g > best2) { best2 = g; }
        }
        
        int ans_here = base + best1 + best2;
        ans = max(ans, ans_here);
        
        // Now compute S_up and D_up for each child of u
        // For child c: S_up[c] = S(c, u) = "side" of everything on u's side except c's subtree
        // = a[u] + sum_{w neighbor of u, w != c} max(0, S(u,w) - K)
        // where S(u,w) = side_d[w] for children w, S(u,par[u]) = S_up[u] for parent
        
        // D_up[c] = "down" of u's side excluding c = S_up[c] + max(0, best gain excluding c)
        
        // We need "sum of all side_contrib excluding c" and "best gain excluding c"
        // Sum of all side_contrib = base - a[u]  (wait, base = a[u] + sum of all sc)
        // For child c, sum excluding c = (base - a[u]) - sc_c + a[u] ... hmm let me redo.
        
        // total_sc = sum of all side contributions (from all neighbors including parent)
        int total_sc = base - a[u]; // base = a[u] + total_sc
        
        // For each child c, S_up[c] = a[u] + (total_sc - max(0, side_d[c] - K))
        // D_up[c] = S_up[c] + max(0, best gain excluding c)
        
        // For "best gain excluding c": need top-2 gains, then for each c pick the best
        // that isn't from c.
        
        // Track which direction gave best1
        // Actually let me re-collect gains with indices
        
        // We need best1 and best2, and for each direction, the best gain excluding that direction
        // gain_excl[i] = best1 if gain[i] != best1, else best2
        // But ties are tricky. Let me track index of best1.
        
        int best1_idx = -1, best2_idx = -1;
        {
            int b1 = 0, b2 = 0;
            int i1 = -1, i2 = -1;
            for (int i = 0; i < (int)contribs.size(); i++) {
                int g = contribs[i].second;
                if (g > b1) { b2 = b1; i2 = i1; b1 = g; i1 = i; }
                else if (g > b2) { b2 = g; i2 = i; }
            }
            best1_idx = i1;
            best2_idx = i2;
            best1 = b1;
            best2 = b2;
        }
        
        // Now for each child c (index i in contribs), compute S_up[c] and D_up[c]
        int idx = (u != 1) ? 1 : 0; // starting index for children in contribs
        // contribs[0] is parent if u!=1, then children follow
        
        for (int c : adj[u]) {
            if (c == par[u]) continue;
            
            int sc_c = contribs[idx].first;
            int gain_c = contribs[idx].second;
            
            S_up[c] = a[u] + (total_sc - sc_c);
            
            // Best gain excluding direction idx
            int best_gain_excl;
            if (idx == best1_idx) {
                best_gain_excl = best2; // use second best
            } else {
                best_gain_excl = best1; // use best (it's from a different direction)
            }
            
            D_up[c] = S_up[c] + max(0LL, best_gain_excl);
            
            idx++;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> n >> K;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    ans = *max_element(a + 1, a + n + 1);
    
    phase1();
    phase2_and_answer();
    
    cout << ans << endl;
    return 0;
}