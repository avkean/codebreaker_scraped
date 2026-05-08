#include <bits/stdc++.h>
using namespace std;

void Init(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
typedef pair<int,int> pii;
const int MAXN = 200000 + 5;
int n,q;
vector<int> g[MAXN];
vector<pii> e; // original directed edges (1-based)
int indeg[MAXN];

int par[20][MAXN], depthArr[MAXN], sz[MAXN], heavy[MAXN];
int head[MAXN], pos[MAXN], curPos;
int valAtPos[MAXN];
int rootNode;

struct Fenwick {
    int n;
    vector<int> bit;
    void init(int _n){ n=_n; bit.assign(n+2,0); }
    void add(int i,int v){ for(; i<=n; i+=i&-i) bit[i]+=v; }
    int sum(int i){ int s=0; for(; i>0; i-=i&-i) s+=bit[i]; return s; }
    int sum(int l,int r){ if(l>r) return 0; return sum(r)-sum(l-1); }
} bit;

void dfs_sz(int u,int p){
    par[0][u]=p;
    depthArr[u] = (p==0 ? 0 : depthArr[p]+1);
    sz[u]=1; heavy[u]=0;
    for(int v: g[u]) if(v!=p){
        dfs_sz(v,u);
        sz[u]+=sz[v];
        if(heavy[u]==0 || sz[v] > sz[heavy[u]]) heavy[u]=v;
    }
}

void dfs_hld(int u,int h){
    head[u]=h;
    pos[u]=++curPos;
    if(heavy[u]) dfs_hld(heavy[u], h);
    for(int v: g[u]) if(v!=par[0][u] && v!=heavy[u]){
        dfs_hld(v, v);
    }
}

int LCA(int u,int v){
    if(depthArr[u] > depthArr[v]) swap(u,v);
    int dif = depthArr[v] - depthArr[u];
    for(int i=18;i>=0;i--) if(dif>>i & 1) v = par[i][v];
    if(u==v) return u;
    for(int i=18;i>=0;i--) if(par[i][u] != par[i][v]) u = par[i][u], v = par[i][v];
    return par[0][u];
}

int query_up_sum(int u,int anc){ // sum of values on edges from u up to anc (exclude anc)
    int res=0;
    while(head[u] != head[anc]){
        res += bit.sum(pos[head[u]], pos[u]);
        u = par[0][head[u]];
    }
    if(u != anc) res += bit.sum(pos[anc]+1, pos[u]);
    return res;
}

int query_down_sum(int anc,int v){ // anc ancestor of v, sum edges anc->v (exclude anc)
    return query_up_sum(v, anc);
}

void Input(){
    cin>>n;
    for(int i=1;i<=n;i++){ g[i].clear(); indeg[i]=0; }
    e.clear();
    for(int i=0;i<n-1;i++){
        int a,b; cin>>a>>b; // input 0-based
        a++; b++; // convert to 1-based
        e.push_back({a,b}); // original a -> b
        // build undirected adjacency for tree structure
        g[a].push_back(b);
        g[b].push_back(a);
        indeg[b]++;
    }
    // root = node with indeg == 0 (exists and unique)
    rootNode = 1;
    for(int i=1;i<=n;i++) if(indeg[i]==0){ rootNode = i; break; }
}

void Bai(){
    // HLD prep
    dfs_sz(rootNode, 0);
    curPos = 0;
    dfs_hld(rootNode, rootNode);
    // binary lifting
    for(int i=1;i<=18;i++)
        for(int j=1;j<=n;j++)
            par[i][j] = par[i-1][ par[i-1][j] ];
    // initial valNode: for each input directed edge a->b, if par[b]==a then val[child]=1 (edge parent->child), else val[child]=0
    vector<int> valNode(n+1, 0);
    for(auto ed: e){
        int a = ed.first, b = ed.second;
        if(par[0][b] == a){
            // a is parent, b is child -> original parent->child
            valNode[b] = 1;
        } else if(par[0][a] == b){
            // b is parent, a is child -> original child->parent -> valNode[a] = 0 (already 0)
            valNode[a] = 0;
        } else {
            // should not happen in valid tree
        }
    }
    bit.init(n);
    for(int v=1; v<=n; v++){
        if(v==rootNode) continue;
        valAtPos[pos[v]] = valNode[v];
        if(valAtPos[pos[v]]) bit.add(pos[v], valAtPos[pos[v]]);
    }

    cin>>q;
    while(q--){
        int t; cin>>t;
        if(t==1){
            int id; cin>>id; // id is 0-based per statement
            int a = e[id].first, b = e[id].second;
            int child;
            if(par[0][b] == a) child = b;
            else child = a; // in valid tree one must be parent of the other
            int cur = valAtPos[pos[child]];
            int now = 1 - cur;
            int delta = now - cur;
            valAtPos[pos[child]] = now;
            if(delta) bit.add(pos[child], delta);
        } else {
            int x,y; cin>>x>>y; x++; y++;
            if(x==y){ cout<<"Yes\n"; continue; }
            int lca = LCA(x,y);
            int len_up = depthArr[x] - depthArr[lca];
            int len_down = depthArr[y] - depthArr[lca];
            int sum_up = query_up_sum(x, lca); // must be 0
            int sum_down = query_down_sum(lca, y); // must be len_down
            if(sum_up==0 && sum_down==len_down) cout<<"Yes\n";
            else cout<<"No\n";
        }
    }
}

int main(){
    Init();
    Input();
    Bai();
    return 0;
}
