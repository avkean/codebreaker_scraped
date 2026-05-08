#include <bits/stdc++.h>
using namespace std;
#define int long long

struct node {
    node *left, *right;
    int S, E, val, lazy;
    node(int _s, int _e) : S(_s), E(_e) {
        left = right = nullptr;
        val = 0;
        lazy = 0;
    }
    void prop(){
        if(S == E) return;
        int M = (S + E) / 2;
        if(left == nullptr){ 
            left = new node(S, M);
            right = new node(M + 1, E);
        }
        if(lazy != 0){
            left->val += lazy * (M - S + 1);
            left->lazy += lazy;
            right->val += lazy * (E - M);
            right->lazy += lazy;
            lazy = 0;
        }
    }
    int qry(int l, int r) {
        if (l > E || r < S) return 0;
        if (l <= S && E <= r) return val;
        prop();
        return left->qry(l, r) + right->qry(l, r);
    }
    void upd(int l, int r, int v) {
        if (l > E || r < S) return;
        if (l <= S && E <= r) {
            val += v * (E - S + 1);
            lazy += v;
            return;
        }
        prop();
        left->upd(l, r, v);
        right->upd(l, r, v);
        val = left->val + right->val;
    }
};
template <class T>
class Wrapper {
    node* root;
public:
    void init(int n) {
        root = new node(0, n); 
    }
    void modify(int l, int r, int value) {
        root->upd(l, r - 1, value);
    }
    int query(int l, int r) {
        return root->qry(l, r - 1);
    }
};

template <class T, int V>
class HeavyLight {
    int parent[V], heavy[V], depth[V];
    int root[V], treePos[V];
    Wrapper<T> tree;
    template <class G>
    int dfs(const G& graph, int v) {
        int size = 1, maxSubtree = 0;
        heavy[v] = -1;
        for (int u : graph[v]) if (u != parent[v]) {
            parent[u] = v;
            depth[u] = depth[v] + 1;
            int subtree = dfs(graph, u);
            if (subtree > maxSubtree) heavy[v] = u, maxSubtree = subtree;
            size += subtree;
        }
        return size;
    }

    template <class BinaryOperation>
    void processPath(int u, int v, BinaryOperation op) {
        for (; root[u] != root[v]; v = parent[root[v]]) {
            if (depth[root[u]] > depth[root[v]]) swap(u, v);
            op(treePos[root[v]], treePos[v] + 1);
        }
        if (depth[u] > depth[v]) swap(u, v);
        op(treePos[u], treePos[v] + 1);
    }

public:
    template <class G>
    void init(const G& graph) {
        int n = graph.size();
        fill_n(heavy, n, -1);
        parent[0] = -1;
        depth[0] = 0;
        dfs(graph, 0);
        for (int i = 0, currentPos = 0; i < n; ++i)
            if (parent[i] == -1 || heavy[parent[i]] != i)
                for (int j = i; j != -1; j = heavy[j]) {
                    root[j] = i;
                    treePos[j] = currentPos++;
                }
        tree.init(n);
    }

    void modifyPath(int u, int v, int value) {
        processPath(u, v, [this, &value](int l, int r) { tree.modify(l, r, value); });
    }

    int queryPath(int u, int v) {
        int res = 0;
        processPath(u, v, [this, &res](int l, int r) { res += tree.query(l, r); });
        return res;
    }
};
///////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////

#define INF 1e9+5
#define MAXN 100005
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n,a,b;
    if (!(cin>>n)) return 0;
    vector<vector<int>> adj(n);
    for (int i=0;i<n-1;i++) {
        cin>>a>>b;
        a--; b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    static HeavyLight<int, MAXN> hld;
    hld.init(adj);
    int q;
    cin>>q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int x,y,z;
            cin>>x>>y>>z;
            hld.modifyPath(x-1,y-1,z);
        } else {
            int x,y;
            cin>>x>>y;
            cout<<hld.queryPath(x-1,y-1)<<"\n";
        }
    }
}
