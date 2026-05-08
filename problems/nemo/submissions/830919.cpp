#include <bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define mp make_pair
#define vi vector<int>
#define fi first
#define se second
#define pii pair<int, pi>
#define ipii pair<pair<pi, int>, int> //index

const int inf = 1e16;
int N,E,minc,T, ans[100'008];
int sz[50'000], parent[50'000];

int fparent(int a) {
    if(parent[a] == a) return a;
    else return parent[a] = fparent(parent[a]);
}

void merge(int a, int b) {
    int pa = fparent(a), pb = fparent(b);
    if(pa == pb) return;
    if(sz[pa] < sz[pb]) swap(pa, pb);
    sz[pa] += sz[pb];
    parent[b] = pa;
    parent[pb] = pa;
    return;
}

void solve() {
    memset(ans, 0, sizeof(ans));
    cin>>N>>E;
    minc = inf;
    vector<ipii> adj(E);
    REP(i,E) {
        int a,b,c,d; cin>>a>>b>>c>>d;
        adj[i] = mp(mp(mp(a,b),c),d);
        sz[a] = 1;
        sz[b] = 1; parent[a] = a; parent[b] = b;
        minc = min(minc, d);
    }
    REP(i,N) {
        sz[i] = 1; parent[i] = i;
    }
    sort(adj.begin(), adj.end(), [](const ipii& a, const ipii& b) { return a.fi.se < b.fi.se;});
    cin >> T;
    vector<ipii> t(T);
    vector<ipii> t1, t2;
    REP(x,T) {
        int a,b,c; cin >> a >> b >> c;
        t[x].fi.fi.fi = a; t[x].fi.fi.se = b;
        t[x].fi.se = c;
        t[x].se = x;
    }
    sort(t.begin(), t.end(), [](const ipii& a, const ipii& b) {
        return a.fi.se < b.fi.se;
    });
    REP(i, T) {
        if(t[i].fi.se < minc) {t1.push_back(t[i]);}
        else t2.push_back(t[i]);
    }
    int ind = 0;
    for(auto &i : t1) {
        int ansx = 0;
        int x = i.fi.fi.fi, y = i.fi.fi.se, timee = i.fi.se;
        while(ind < E && adj[ind].fi.se <= timee) {
            int node1 = adj[ind].fi.fi.fi; int node2 = adj[ind].fi.fi.se;
            int par1 = fparent(node1); int par2 = fparent(node2);
            if(par1 != par2) {merge(par1, par2);}
            ind++;
        }
        if(fparent(x) == fparent(y)) ansx++;
        ans[i.se] = ansx;
    }
    sort(adj.begin(), adj.end(), [](const ipii& a, const ipii& b) {
        return a.se > b.se;
    });
    REP(i, N) {sz[i]=1;parent[i] = i;}
    ind = 0;
    sort(t2.begin(), t2.end(), [](const ipii& a, const ipii& b) {
        return a.fi.se > b.fi.se;
    });
    for(auto &i : t2) {
        int ansx = 0;
        int x = i.fi.fi.fi, y = i.fi.fi.se, timee = i.fi.se;
        while(ind < E && adj[ind].se >= timee) {
            int node1 = adj[ind].fi.fi.fi; int node2 = adj[ind].fi.fi.se;
            int par1 = fparent(node1); int par2 = fparent(node2);
            if(par1 != par2) merge(par1, par2);
            ind++;
        }
        if(fparent(x) == fparent(y)) ansx ++;
        ans[i.se] = ansx;
    }
    REP(i,T) {cout << (ans[i] ? "Y" : "N"); cout << "\n";}
    return;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}