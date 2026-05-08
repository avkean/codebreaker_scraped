#include <iostream>
#include <vector>
using namespace std;

const long long MOD = 1e9 + 7;

namespace fastio {
    char buf[1 << 22], *p1 = buf, *p2 = buf;
    inline char gc() {
        if (p1 == p2) {
            p2 = (p1 = buf) + fread(buf, 1, 1 << 22, stdin);
            if (p1 == p2) return EOF;
        }
        return *p1++;
    }
    inline long long read() {
        long long x = 0; char c = gc(); bool neg = false;
        while (c < '0' || c > '9') { if (c == '-') neg = true; c = gc(); }
        while (c >= '0' && c <= '9') { x = x * 10 + c - '0'; c = gc(); }
        return neg ? -x : x;
    }
}
#define read fastio::read

const int MAXN = 100005;

struct RawEdge { int u, v; long long d, t; };
RawEdge rawEdges[MAXN];

struct AdjEdge { int to, eid; long long d; };
vector<AdjEdge> adj[MAXN];

int N; long long G;

int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int headChain[MAXN], pos[MAXN];
int parentEdge[MAXN];
long long distRoot[MAXN];
long long edgeDist[MAXN];
int timer_val = 0;

void dfs(int v, int p, int d, long long dist) {
    par[v] = p; dep[v] = d; sz[v] = 1;
    distRoot[v] = dist;
    heavy[v] = -1;
    int maxSz = 0;
    for (auto& e : adj[v]) {
        if (e.to == p) continue;
        parentEdge[e.to] = e.eid;
        edgeDist[e.to] = e.d;
        dfs(e.to, v, d + 1, dist + e.d);
        sz[v] += sz[e.to];
        if (sz[e.to] > maxSz) { maxSz = sz[e.to]; heavy[v] = e.to; }
    }
}

void decompose(int v, int h) {
    headChain[v] = h;
    pos[v] = timer_val++;
    if (heavy[v] != -1) decompose(heavy[v], h);
    for (auto& e : adj[v]) {
        if (e.to == par[v] || e.to == heavy[v]) continue;
        decompose(e.to, e.to);
    }
}

struct Node {
    long long sumToll;
    long long sumTollChildDist;
    long long sumTollParDist;
};

Node seg[4 * MAXN];
long long childDistArr[MAXN];
long long parDistArr[MAXN];

Node combine(const Node& a, const Node& b) {
    return {(a.sumToll + b.sumToll) % MOD,
            (a.sumTollChildDist + b.sumTollChildDist) % MOD,
            (a.sumTollParDist + b.sumTollParDist) % MOD};
}

void build(int node, int l, int r) {
    seg[node] = {0, 0, 0};
    if (l == r) return;
    int mid = (l + r) / 2;
    build(2*node, l, mid);
    build(2*node+1, mid+1, r);
}

void update(int node, int l, int r, int idx, long long newToll) {
    if (l == r) {
        long long t = newToll % MOD;
        seg[node].sumToll = t;
        seg[node].sumTollChildDist = t * childDistArr[idx] % MOD;
        seg[node].sumTollParDist   = t * parDistArr[idx] % MOD;
        return;
    }
    int mid = (l + r) / 2;
    if (idx <= mid) update(2*node, l, mid, idx, newToll);
    else update(2*node+1, mid+1, r, idx, newToll);
    seg[node] = combine(seg[2*node], seg[2*node+1]);
}

Node query(int node, int l, int r, int ql, int qr) {
    if (ql > qr) return {0, 0, 0};
    if (ql == l && qr == r) return seg[node];
    int mid = (l + r) / 2;
    if (qr <= mid) return query(2*node, l, mid, ql, qr);
    if (ql > mid) return query(2*node+1, mid+1, r, ql, qr);
    return combine(query(2*node, l, mid, ql, mid),
                   query(2*node+1, mid+1, r, mid+1, qr));
}

int up[MAXN][17];
void buildLCA() {
    for (int v = 1; v <= N; v++) up[v][0] = par[v];
    for (int j = 1; j < 17; j++)
        for (int v = 1; v <= N; v++)
            up[v][j] = up[up[v][j-1]][j-1];
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int j = 0; j < 17; j++) if ((diff >> j) & 1) u = up[u][j];
    if (u == v) return u;
    for (int j = 16; j >= 0; j--)
        if (up[u][j] != up[v][j]) { u = up[u][j]; v = up[v][j]; }
    return up[u][0];
}

Node queryUpward(int v, int stopAnc) {
    Node result = {0, 0, 0};
    while (headChain[v] != headChain[stopAnc]) {
        result = combine(result, query(1, 0, N-1, pos[headChain[v]], pos[v]));
        v = par[headChain[v]];
    }
    if (pos[stopAnc] + 1 <= pos[v]) {
        result = combine(result, query(1, 0, N-1, pos[stopAnc] + 1, pos[v]));
    }
    return result;
}

long long solve(int X, int Y) {
    int L = lca(X, Y);
    long long dX = distRoot[X] % MOD;
    long long dL = distRoot[L] % MOD;

    long long pathDist = (distRoot[X] % MOD + distRoot[Y] % MOD + 2*MOD - 2*dL) % MOD;

    // X-side: edges from X up to L (traveling deeper→shallower, from_node=child v)
    // contribution per edge: T * (dX - distRoot[v])
    // total X-side: dX * sumToll_X - sumTollChildDist_X
    Node xSide = queryUpward(X, L);
    long long xContrib = (dX * xSide.sumToll % MOD - xSide.sumTollChildDist + MOD) % MOD;

    // Y-side: edges from Y up to L (traveling shallower→deeper, from_node=par[v])
    // contribution per edge: T * (dX + distRoot[par[v]] - 2*dL)
    // total Y-side: (dX - 2*dL) * sumToll_Y + sumTollParDist_Y
    Node ySide = queryUpward(Y, L);
    long long coeff = (dX + 2*MOD - 2*dL) % MOD;
    long long yContrib = (coeff * ySide.sumToll % MOD + ySide.sumTollParDist) % MOD;

    return (G % MOD * pathDist % MOD + xContrib + yContrib) % MOD;
}

int main() {
    N = read(); G = read();

    for (int i = 1; i <= N-1; i++) {
        int a = read(), b = read();
        long long d = read(), t = read();
        rawEdges[i] = {a, b, d, t};
        adj[a].push_back({b, i, d});
        adj[b].push_back({a, i, d});
    }

    par[1] = 1;
    dfs(1, 1, 0, 0);
    buildLCA();

    timer_val = 0;
    decompose(1, 1);
    build(1, 0, N-1);

    for (int v = 1; v <= N; v++) {
        childDistArr[pos[v]] = distRoot[v] % MOD;
        parDistArr[pos[v]] = (v == 1) ? 0 : (distRoot[v] - edgeDist[v]) % MOD;
    }

    for (int v = 2; v <= N; v++) {
        update(1, 0, N-1, pos[v], rawEdges[parentEdge[v]].t);
    }

    int Q = read();
    while (Q--) {
        int type = read();
        if (type == 0) {
            int X = read(), Y = read(); long long T = read();
            int child = (par[X] == Y) ? X : Y;
            update(1, 0, N-1, pos[child], T);
        } else {
            int X = read(), Y = read();
            printf("%lld\n", solve(X, Y));
        }
    }

    return 0;
}