#include<bits/stdc++.h>
using namespace std;

typedef vector<unordered_map<int, int>> graph;

int n, k, r;
long long total;
bool v[200000] = {0};

void del(int n, graph& g){
    for(auto [k, w] : g[n]){
        total -= g[k][n];
        g[k].erase(n);
    }
    g[n].clear();
}

pair<int, long long> dfs(int r, graph& g){
    int n = g.size();
    
    vector<bool> visited(n, false);
    int deepest = -1;
    long long maxdepth = -1;
    
    stack<pair<int, long long>> st;
    st.push(make_pair(r, 0));
    
    while(!st.empty()){
        int node = st.top().first;
        long long depth = st.top().second;
        st.pop();
        
        if(depth > maxdepth){
            deepest = node;
            maxdepth = depth;
        }
        // cout << node << ", " << depth << endl;
        if(visited[node] == true) continue;
        visited[node] = true;
        
        for(auto [k, w] : g[node]){
            if (!visited[k]) st.push(make_pair(k, depth + w));
        }
    }

    return make_pair(deepest, maxdepth);
}

void trim(graph& g){
    int n = g.size();
    
    vector<bool> visited(n, false);
    
    stack<int> st;
    st.push(r);
    
    while(!st.empty()){
        int node = st.top();
        st.pop();
        
        if(g[node].size() == 1 && !v[node]){
            del(node, g);
            continue;
        }
        if(visited[node] == true) continue;
        visited[node] = true;
        
        st.push(node);
        for(auto [k, w] : g[node]){
            if (!visited[k]) st.push(k);
        }
    }
}

int main(){
    // cout << "hi" << endl;
    cin >> n >> k;
    // cout << n << " " << k << endl;
    graph t(n);
    for(int i = 0; i < k; i++){
        cin >> r;
        v[r] = true;
    }
    for(int a, b, c, i = 1; i < n; i++){
        cin >> a >> b >> c;
        total += c;
        t[a][b] = c;
        t[b][a] = c;
    }

    // cout << total << endl;
    trim(t);
    // cout << total << endl;
    pair<int, long long> p = dfs(r, t);
    // cout << "deepest: " << p.first << ", " << p.second << endl;
    p = dfs(p.first, t);
    // cout << "deepest: " << p.first << ", " << p.second << endl;
    cout << 2 * total - p.second << endl;
}

/*
7 3
4 0 6
0 2 4
2 4 3
4 5 2
2 1 1
1 3 5
1 6 2
*/