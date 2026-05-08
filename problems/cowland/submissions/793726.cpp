#include<bits/stdc++.h>
using namespace std;

/* so obvious solution is hld. but wanted to practice subtree trick for the 280221438th time so here it is
it's really neat imo and heavily relies on "chxor" operation for path update.
*/

template <class T>
struct node {
    int s,e; T xorv; T xxor; node *l,*r;
    node(int ss,int ee,T a[] = nullptr): s(ss),e(ee),xorv(T()),xxor(T()),l(nullptr),r(nullptr) {
    }
    void make_child() {
        if (s==e || l) return;
        int m=(s+e)>>1;
        l=new node<T>(s,m);
        r=new node<T>(m+1,e);
    }
    void apply_xor(T v) {
        xxor ^= v;
        xorv ^= ((e-s+1)%2==0 ? 0 : v);
    }
    void push() {
        if (s==e || !l) return;
        if (xxor!=0) { l->apply_xor(xxor); r->apply_xor(xxor); xxor=0; }
    }
    void pull() {
        if (!l) return;
        xorv = l->xorv ^ r->xorv;
    }
    void chxor(int x,int y,T v) {
        if (x>e || y<s) return;
        if (x<=s && e<=y) { apply_xor(v); return; }
        make_child(); push();
        l->chxor(x,y,v); r->chxor(x,y,v); pull();
    }
    T range_xor(int x,int y) {
        if (x>e || y<s) return 0;
        if (x<=s && e<=y) return xorv;
        if (!l) return xorv;
        push();
        return l->range_xor(x,y) ^ r->range_xor(x,y);
    }
    ~node(){ delete l; delete r; }
};


constexpr int MAXN = 1e5+10;
int n,q;
int timer = 0;
int tin[MAXN], tout[MAXN];
int values[MAXN] = {0};
vector<vector<int>> adj(MAXN);

void dfs(int u, int pa = -1) {
    tin[u] = timer++;
    for (int v : adj[u]) {
        if (v==pa) continue;
        dfs(v, u);
    }
    tout[u] = timer-1;
}

// Binary lifting LCA on rooted tree with 0-based vertices.
// Usage: LCA lca(adj, root); int w = lca.query(u,v); // lca wrt root r: query(u,v,r).

struct LCA {
    int n,lg; std::vector<std::vector<int>> g,up; std::vector<int> dep,tin,tout; int tim;
    LCA(const std::vector<std::vector<int>>& adj,int root=0) { build(adj,root); }
    LCA() : n(0),lg(0),tim(0) {}
    void build(const std::vector<std::vector<int>>& adj,int root=0) {
        g=adj; n=(int)g.size(); lg=1; while ((1<<lg) <= n) lg++; tim=0;
        up.assign(lg,std::vector<int>(n,-1)); dep.assign(n,0); tin.assign(n,0); tout.assign(n,0);
        dfs(root,root);
    }
    void dfs(int u,int p) {
        tin[u]=tim++; up[0][u]=p;
        for (int j=1;j<lg;j++) up[j][u]=up[j-1][u]==-1? -1: up[j-1][up[j-1][u]];
        for (int v : g[u]) if (v!=p) { dep[v]=dep[u]+1; dfs(v,u); }
        tout[u]=tim-1;
    }
    bool check(int u,int v) const { return tin[u]<=tin[v] && tout[v]<=tout[u]; } // u is ancestor of v?
    int query(int u,int v) const {
        if (check(u,v)) return u; if (check(v,u)) return v;
        if (dep[u]>dep[v]) std::swap(u,v);
        for (int j=lg-1;j>=0;j--) if (up[j][u]!=-1 && !check(up[j][u],v)) u=up[j][u];
        return up[0][u];
    }
    int kth_parent(int u, int k) { for (int j=0;j<lg && u!=-1;j++) if (k>>j&1) u=up[j][u]; return u; }
    int query(int u, int v, int r) { return (query(u, v) ^ query(r, u) ^ query(r, v)); }
    int dist(int u, int v) { int w=query(u,v); return dep[u] + dep[v] - dep[w] * 2; }
    bool is_on_path(int u, int v, int x) { // x is on path u<->v?
        int w = query(u,v); return (check(x,u) && check(w,x)) || (check(x,v) && check(w,x));
    }
};


int main() {
    cin>>n>>q;
    node<int> *seg = new node<int>(0, n+1);
    vector<int> init_values(n+1);
    for (int i = 1; i <= n; i++) {
        cin>>init_values[i];
    }
    for (int i = 0; i < n-1; i++) {
        int a,b;cin>>a>>b;
        adj[a].push_back(b); adj[b].push_back(a);
    }
    LCA lca(adj, 1);
    dfs(1);

    auto set = [&](int p, int v) {
        // since S(u) = xor of all nodes from root to u,
        // the affected range is u and its subtree nodes.
        // the value of u changes from values[p] to v,
        // so the value of some subtree node v changes from C ^ values[p] to C ^ v (where C is some constant)
        // notice this is just equivalent to the chxor operation: (C ^ values[p]) ^ (values[p] ^ v) = C ^ v.
        int delta = values[p] ^ v;
        int l = tin[p], r = tout[p];
        seg->chxor(l, r, delta);
        values[p] = v;
    };

    auto query = [&](int i, int j) {
        // the standard subtree trick way is to query root..i and then root..j, 
        // then root..w, and then add/subtract accordingly.
        // but here there is no "subtract".
        // instead, neat observation: since any number xor itself is 0,
        // the parts that are included twice, simply get cancelled out. these double counted parts
        // are exactly "root..w" (including w).
        // small detail - w is now also cancelled out but we want to include it, so xor it back.
        int w = lca.query(i,j);
        i = tin[i]; j = tin[j];
        int res = seg->range_xor(i, i) ^ seg->range_xor(j, j) ^ values[w];
        return res;
    };

    // initially...
    for (int i = 1; i <= n; i++) {
        set(i, init_values[i]);
    }

    while (q--) {
        int op; cin>>op;
        if (op==1) {
            int p,v;cin>>p>>v;
            set(p, v);
        } else {
            int i, j; cin>>i>>j;
            cout<<query(i,j)<<"\n";
        }
    }
}