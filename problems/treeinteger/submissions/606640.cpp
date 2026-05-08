#include <bits/stdc++.h>
using namespace std;
 
typedef long long ll;
 
// We choose “infinities” that are safely outside any possible value.
// (Given fixed values up to 1e5 and distances at most ~1e5, these bounds are safe.)
const ll NEG_INF = -1000000000LL;
const ll POS_INF = 1000000000LL;
 
// Global variables (we work with vertices numbered 1..N)
int N, K;
vector<vector<int>> adj;     // adjacency list of the tree
vector<ll> lowBound, upBound; // Allowed intervals [L_v, R_v] for each vertex v
vector<ll> assignVal;        // Final assignment for each vertex v
 
// --- Phase 1: Propagate interval constraints using multi-source BFS ---
// All fixed vertices (given with an integer) are pushed initially.
void propagateIntervals(const vector<int>& fixedVertices) {
    queue<int> q;
    for (int v : fixedVertices) {
        q.push(v);
    }
    while (!q.empty()){
        int u = q.front();
        q.pop();
        for (int v : adj[u]){
            bool updated = false;
            // For edge (u,v): if u’s allowed values are [L_u,R_u],
            // then v must lie in [L_u - 1, R_u + 1].
            ll newLow = lowBound[u] - 1;
            ll newUp  = upBound[u] + 1;
            // Update v’s lower bound if the new lower bound is higher.
            if (newLow > lowBound[v]){
                lowBound[v] = newLow;
                updated = true;
            }
            // Update v’s upper bound if the new upper bound is lower.
            if (newUp < upBound[v]){
                upBound[v] = newUp;
                updated = true;
            }
            if (updated)
                q.push(v);
        }
    }
}
 
// --- Phase 2: Assign actual integer values via DFS ---
// We use an iterative DFS (with a stack) so as not to worry about recursion depth.
bool assignValues(int start) {
    assignVal.assign(N+1, 0);
    vector<bool> visited(N+1, false);
    // Stack for DFS; we push vertices as we assign them.
    stack<int> st;
    st.push(start);
    // For the root, choose the lowest possible value from its interval.
    assignVal[start] = lowBound[start];
    visited[start] = true;
    while(!st.empty()){
        int u = st.top();
        st.pop();
        for (int v : adj[u]){
            if (!visited[v]){
                // From u (with assigned value x) the only possibilities for v are:
                // candidate1 = x + 1, candidate2 = x - 1.
                ll candidate1 = assignVal[u] + 1;
                ll candidate2 = assignVal[u] - 1;
                bool possible = false;
                ll chosen;
                // Prefer candidate1 if it lies in v’s interval.
                if (candidate1 >= lowBound[v] && candidate1 <= upBound[v]){
                    chosen = candidate1;
                    possible = true;
                }
                // Otherwise try candidate2.
                else if (candidate2 >= lowBound[v] && candidate2 <= upBound[v]){
                    chosen = candidate2;
                    possible = true;
                }
                if (!possible)
                    return false; // No valid assignment for v!
                assignVal[v] = chosen;
                visited[v] = true;
                st.push(v);
            } else {
                // If already assigned, verify the edge (u,v) satisfies |a(u)-a(v)| == 1.
                if (abs(assignVal[u] - assignVal[v]) != 1)
                    return false;
            }
        }
    }
    return true;
}
 
// --- Main function ---
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    cin >> N;
    adj.assign(N+1, vector<int>());
    // Read the N-1 edges (the graph is a tree).
    for (int i = 1; i <= N-1; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    cin >> K;
    // Initialize each vertex’s allowed interval as “all numbers”
    lowBound.assign(N+1, NEG_INF);
    upBound.assign(N+1, POS_INF);
 
    vector<int> fixedVertices; // to record which vertices have fixed numbers
    for (int i = 0; i < K; i++){
        int v; ll p;
        cin >> v >> p;
        // For a fixed vertex, its interval is exactly [p, p].
        lowBound[v] = p;
        upBound[v] = p;
        fixedVertices.push_back(v);
    }
 
    // Propagate interval constraints from all fixed vertices.
    propagateIntervals(fixedVertices);
 
    // Check feasibility: if for any vertex the interval is empty then no assignment exists.
    for (int v = 1; v <= N; v++){
        if (lowBound[v] > upBound[v]){
            cout << "No\n";
            return 0;
        }
    }
 
    // Now assign actual values.
    // (Since the tree is connected, we may pick any vertex as root. We choose vertex 1.)
    if (!assignValues(1)){
        cout << "No\n";
        return 0;
    }
 
    // As a final check, verify every edge satisfies |a(u)-a(v)| == 1.
    for (int u = 1; u <= N; u++){
        for (int v : adj[u]){
            if (abs(assignVal[u] - assignVal[v]) != 1){
                cout << "No\n";
                return 0;
            }
        }
    }
 
    // If we reached here, we have found a valid assignment.
    cout << "Yes\n";
    for (int v = 1; v <= N; v++){
        cout << assignVal[v] << "\n";
    }
 
    return 0;
}
