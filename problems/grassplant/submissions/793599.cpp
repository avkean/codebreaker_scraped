#include <vector>
#include <iostream>


using namespace std;
using ll = long long;

#define dbg1(a) cerr << #a << " = " << a << '\n';

#define dbg2(a,b) cerr << #a << " = " << a << ", " \
                       << #b << " = " << b << '\n';

#define dbg3(a,b,c) cerr << #a << " = " << a << ", " \
                         << #b << " = " << b << ", " \
                         << #c << " = " << c << '\n';

#define dbgvec(v) do { \
    cerr << #v << " = [ "; \
    for (auto &x : v) cerr << x << " "; \
    cerr << "]\n"; \
} while(0)

#define dbgset(s) do { \
    cerr << #s << " = { "; \
    for (auto &x : s) cerr << x << " "; \
    cerr << "}\n"; \
} while(0)

#define dbgmap(m) do { \
    cerr << #m << " = { "; \
    for (auto &p : m) cerr << "(" << p.first << ":" << p.second << ") "; \
    cerr << "}\n"; \
} while(0)

// Good Segment Tree Implementation
struct node {
    int s, e;
    int m;
    ll val=0;
    ll lazy=0;
    node *l=nullptr, *r=nullptr;

    node (int _s, int _e){
        s = _s;
        e = _e;
        m = (s + e) / 2;
    }

    void makechild(){
        if (l==nullptr){
            l = new node(s, m); r = new node(m+1, e);
        }
    }

    void prop(){
        if (s==e) return;
        makechild();
        if (lazy!=0){
            l->push(lazy);
            r->push(lazy);
            lazy=0;
        }
    }

    void push(ll v){
        val+=(e-s+1) *v;
        lazy+=v;
    }

    void update(int x, int y, ll v){
        prop();
        if (x==s && y==e){
            push(v); return;
        }
        if (y <= m){
            l->update(x, y, v);
        } else if (x > m){
            r->update(x, y, v);
        } else{
            l->update(x, m, v);
            r->update(m+1, y, v);
        }
        val = r->val + l->val;
    }

    ll query(int x, int y){
        prop();
        if (x==s && y == e) return val;
        if (y <= m){
            return l->query(x, y);
        }
        if (x>m){
            return r->query(x, y);
        }
        return l->query(x, m) + r->query(m+1, y);
    }
};

struct HLD{
    public:
        vector<vector<int>> adj;
        vector<int> sizes, heavy, depth, preorder, chain, parent;

        node* LazyTree;

        // Assuming adj1 to be 0-indexed
        HLD(vector<vector<int>> adj1, int n): adj(adj1), sizes(n), heavy(n), depth(n), preorder(n), chain(n), parent(n){
            LazyTree = new node(0, n-1);
            dfs1(0, -1, 0);
            dfs2(0, -1, 0);
            dfs3(0, -1, false);
            // dbgvec(heavy);
        }
        void dfs1(int x, int p, int d){
            int max_size = 0;
            int heavy_node = -1;
            sizes[x] = 1;
            for (int n: adj[x]){
                if (n==p) continue;
                dfs1(n, x, d+1);
                sizes[x]+=sizes[n];
                if (sizes[n] > max_size){
                    max_size = sizes[n];
                    heavy_node = n;
                }
            }
            parent[x] = p;
            depth[x] = d + 1;
            heavy[x] = heavy_node;
        };

        int dfs2(int x, int p, int c){
            preorder[x] = c;
            c++;
            if (heavy[x]!=-1) c = dfs2(heavy[x], x, c);
            for (int n: adj[x]){
                if (n==p || n==heavy[x]) continue;
                c = dfs2(n, x, c);
            }
            return c;
        }

        void dfs3(int x, int p, bool is_heavy){
            if (is_heavy){chain[x] = chain[p];}
            else{chain[x] = x;}
            for (int n: adj[x]){
                if (n==p) continue;
                dfs3(n, x, n==heavy[x]);
            }
        }

        int lca(int u, int v){
            while (chain[u] != chain[v]){
                if (depth[chain[u]] < depth[chain[v]]){
                    swap(u, v);
                }
                u = parent[chain[u]];
            }
            if (depth[u] < depth[v]){
                swap(u, v);
            }
            return v;
        }

        ll query_path(int u, int v){
            ll res = 0;
            while (chain[u] != chain[v]){
                if (depth[chain[u]] < depth[chain[v]]) swap(u, v);
                int start = preorder[chain[u]];
                int end = preorder[u];
                res += LazyTree->query(start, end);
                u = parent[chain[u]];
            }
            if (depth[u] < depth[v]) swap(u, v);
            res += LazyTree->query(preorder[v], preorder[u]);
            return res;
        }

        // Update all nodes along path u -> v by x
        void update_path(int u, int v, ll x){
            while (chain[u] != chain[v]){
                if (depth[chain[u]] < depth[chain[v]]) swap(u, v);
                int start = preorder[chain[u]];
                int end = preorder[u];
                LazyTree->update(start, end, x);
                u = parent[chain[u]];
            }
            // now u and v are on the same chain
            if (depth[u] < depth[v]) swap(u, v);
            LazyTree->update(preorder[v], preorder[u], x);
        }
};

int main(){
    int n, q;
    cin >> n >> q;
    vector<vector<int>> adj(n);
    for (int i=0; i<n-1; i++){
        int a, b;
        cin >> a >> b;
        adj[--a].push_back(--b);
        adj[b].push_back(a);
    }

    HLD* hld = new HLD(adj, n);
    for (int i=0; i<q; i++){
        char ch;
        int u, v;
        cin >> ch >> u >> v;
        if (ch=='P'){
            int lca = hld->lca(--u, --v);
            hld->update_path(u, v, 1);
            hld->update_path(lca, lca, -1);
        } else{
            int lca = hld->lca(--u, --v);
            cout << hld->query_path(u, v)-hld->query_path(lca, lca) << endl;
        }
    }

    return 0;
}