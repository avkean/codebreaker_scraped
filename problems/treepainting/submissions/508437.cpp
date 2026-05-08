#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MOD 1000000007
#define INF 1000000000000000000

struct node {
    int s, e, m, v, lz;
    node *l, *r;
    node(int _s, int _e) {
        s = _s, e = _e, m = (s+e)/2, v = 0, lz = 0;
        if(s != e) {
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }
    void prop() {
        if(lz == 0) return;
        v += lz;
        if(s != e) {
            l->lz += lz;
            r->lz += lz;
        }
        lz = 0;
    }
    void radd(int x, int y, int val) {
        prop();
        if(x <= s && e <= y) {lz += val; return;}
        else if(x > m) r->radd(x, y, val);
        else if(y <= m) l->radd(x, y, val);
        else l->radd(x, y, val), r->radd(x, y, val);
        l->prop(); r->prop();
        v = max(l->v, r->v);
    }
    int rmax(int x, int y) {
        prop();
        if(x <= s && e <= y) return v;
        else if(x > m) return r->rmax(x, y);
        else if(y <= m) return l->rmax(x, y);
        else return max(l->rmax(x, y), r->rmax(x, y));
    }
} *root;

vector<int> adj[100000];
int pre[100000], post[100000], nxt[100000], p[100000][17], depth[100000], cur;

void dfs(int x, int pa, int d) {
    pre[x] = cur++;
    depth[x] = d;
    p[x][0] = pa;
    for(int i = 1; i < 17; i++) {
        if(p[x][i-1] == -1) break;
        p[x][i] = p[p[x][i-1]][i-1];
    }
    for(int i : adj[x]) if(i != pa) dfs(i, x, d+1);
    post[x] = cur-1;
}

int lca(int x, int y) {
    if(depth[x] < depth[y]) swap(x, y);
    int h = depth[x] - depth[y];
    for(int i = 0; i < 17; i++) {
        if(h&(1<<i)) x = p[x][i];
    }
    if(x == y) return x;
    for(int i = 16; i >= 0; i--) {
        if(p[x][i] == p[y][i]) continue;
        x = p[x][i]; y = p[y][i];
    }
    return p[x][0];
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, q, x, y;
    cin >> n >> q;
    for(int i = 0; i < n-1; i++) {
        cin >> x >> y;
        x--; y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    memset(p, -1, sizeof(p));
    memset(nxt, -1, sizeof(nxt));
    dfs(0, -1, 0);
    root = new node(0, n-1);
    for(int i = 0; i < n; i++) root->radd(pre[i], post[i], 1);
    while(q--) {
        cin >> x;
        if(x == 1) {
            cin >> x;
            x--;
            if(nxt[x] != -1) root->radd(pre[nxt[x]], post[nxt[x]], 1);
            nxt[x] = -1;
            while(true) {
                int cur = root->rmax(pre[x], pre[x]);
                for(int i = 16; i >= 0; i--) {
                    if(p[x][i] != -1 && root->rmax(pre[p[x][i]], pre[p[x][i]]) == cur) x = p[x][i];
                }
                if(x == 0) break;
                root->radd(pre[x], post[x], -1);
                if(nxt[p[x][0]] != -1) root->radd(pre[nxt[p[x][0]]], post[nxt[p[x][0]]], 1);
                nxt[p[x][0]] = x;
                x = p[x][0];
            }
        } else if(x == 2) {
            cin >> x >> y;
            x--; y--;
            cout << root->rmax(pre[x], pre[x]) + root->rmax(pre[y], pre[y]) - 2*root->rmax(pre[lca(x,y)], pre[lca(x,y)]) + 1 << '\n';
        } else {
            cin >> x;
            x--;
            cout << root->rmax(pre[x], post[x]) << '\n';
        }
    }
}
