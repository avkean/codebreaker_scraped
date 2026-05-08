#include "swap.h"
#include <bits/stdc++.h>
using namespace std;

#define MOD 1000000007
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()

#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
#define REP(i, n) for(int i = 0; i < n; i++)
#define RREP(i, n) for(int i = n-1; i >= 0; i--)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
#define rev(x) x, vector<x>, greater<x>

struct edge {
    int u, v, w;
    edge() {}
    edge(int _u, int _v, int _w) : u(_u), v(_v), w(_w) {} 
};

bool operator<(edge a, edge b) {
    return a.w < b.w;
}

int n, m, T;
vector<edge> G;
vi fa, st, en, dep, val;
vb line;
vvi child, par;

int find(int x) {
    if(fa[x] == x) {
        return x;
    }
    return fa[x] = find(fa[x]);
}

void merge(int u, int v, int w) {
    int pu = find(u), pv = find(v);
    if(pu == pv) {
        if(line[pu]) {
            fa[pu] = ++T;
            val[T] = w;
            child[T][0] = pu;
            //cerr<<T<<' '<<u<<' '<<w<<endl;
        }
        return;
    }
    else {
        fa[pu] = fa[pv] = ++T;
        val[T] = w;
        child[T][0] = pu, child[T][1] = pv;
        if(line[pu] && line[pv]) {
            if(st[pu] == u) {
                swap(st[pu], en[pu]);
            }
            if (en[pv] == v) {
                swap(st[pv], en[pv]);
            }
            if(en[pu] == u && st[pv] == v) {
                line[T] = 1, st[T] = st[pu], en[T] = en[pv];
            }
        }
    }
}

void dfs(int u, int f, int d) {
	if(u == -1) {
        return;
    }
    //cerr<<u<<' '<<f<<endl;
    dep[u] = d;
    par[u][0] = f;
    FOR(i, 1, 21) {
        if(par[u][i - 1] != -1) {
            par[u][i] = par[par[u][i - 1]][i - 1];
        }
    }
    REP(k, 2) {
        dfs(child[u][k], u, d+1);
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        swap(u, v);
    }
    int diff = dep[u] - dep[v];
    RREP(i, 21) {
        if ((diff >> i) & 1) {
            u = par[u][i];
        }
    }
    if (u == v) {
        return u;
    }
    RREP(i, 21) {
        if (par[u][i] != par[v][i]) {
            u = par[u][i], v = par[v][i];
        }
    }
    return par[u][0];
}

void init(int N, int M, vi U, vi V, vi W) {
    n = N, m = M;
    T = n-1;
    REP(i, m) {
        G.pushb(edge(U[i], V[i], W[i]));
    }
    sort(all(G));    
    REP(i, 3*n) {
        fa.pushb(i);
    }
    st = en = val = dep = vi(3*n);
    line = vb(3*n, false);
    child = vvi(3*n, vi(2, -1));
    par = vvi(3*n, vi(21, -1));
    REP(i, n) {
        st[i] = en[i] = i;
        line[i] = true;
    }
    REP(i, m) {
        int u = G[i].u, v = G[i].v, w = G[i].w;
        merge(u, v, w);
    }
    dfs(T, -1, 0);
    /*
    REP(i, T+1) {
        REP(j, 21) {
            cerr<<par[i][j]<<' ';
        }
        cerr<<endl;
    }
    REP(i, T+1) {
        cerr<<val[i]<<' '<<line[i]<<endl;
    }*/
}

int getMinimumFuelCapacity(int X, int Y) {
    int ans = lca(X, Y);
    //cerr<<'e'<<ans<<endl;
    if (!line[ans]) {
        return val[ans];
    }
    RREP(i, 21) {
        if(par[ans][i] != -1 && line[par[ans][i]]) {
            ans = par[ans][i];
        }
    }
    if (ans == T) {
        return -1;
    }
    return val[par[ans][0]];    
}