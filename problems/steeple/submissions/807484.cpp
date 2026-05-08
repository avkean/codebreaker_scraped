#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define fi first
#define se second

using ll = long long;
const ll MAXN = 255;

struct Edge {
    ll u, cap, rev;
};

vector<Edge> edges[MAXN];

struct Dinic {
    ll src, sink;
    vector<ll> level, it;

    Dinic(ll n, ll s, ll t) {
        src = s;
        sink = t;
        level.assign(n, -1);
        it.assign(n, 0);
    }

    void ae(ll v, ll u, ll w) {
        edges[v].push_back({u, w, edges[u].size()});
        edges[u].push_back({v, 0, edges[v].size()-1});
    }

    bool reachable() {
        fill(all(level), -1);
        level[src] = 0;
        queue<ll> q;
        q.push(src);
        while (!q.empty()) {
            ll v = q.front();
            q.pop();

            for (auto[u, cap, rev] : edges[v]) {
                if (cap <= 0 || level[u] != -1) continue;
                level[u] = level[v] + 1;
                q.push(u);
            }
        }

        return (level[sink] != -1);
    }

    ll dfs(ll v, ll push) {
        if (v == sink) return push;
        if (push == 0) return 0;

        for (ll& i = it[v]; i < edges[v].size(); i++) {
            auto&[u, cap, rev] = edges[v][i];

            if (cap <= 0 || level[u] != level[v]+1) continue;

            ll bottle_neck = dfs(u, min(push, cap));
            if (bottle_neck == 0) continue;

            cap -= bottle_neck;
            edges[u][rev].cap += bottle_neck;
            return bottle_neck;
        }
        
        return 0;
    }

    ll max_flow() {
        ll mxflow = 0;
        while (reachable()) {
            fill(all(it), 0);
            while (ll f = dfs(src, 1e18)) mxflow += f;
        }

        return mxflow;
    }
};

struct line {
    ll x1, y1, x2, y2;
};

bool sijeku(const line& p, const line& q) {
    return (p.y1 >= q.y1 && p.y1 <= q.y2 && p.x1 <= q.x1 && p.x2 >= q.x1);
}

void solve() {
    ll n; cin >> n;
    vector<line> hori, vert;
    for (ll i = 0; i < n; i++) {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        if (x1 == x2) vert.push_back({x1, y1, x2, y2});
        if (y1 == y2) hori.push_back({x1, y1, x2, y2});
    }

    Dinic dinic(MAXN, 0, MAXN-1);

    for (ll i = 0; i < hori.size(); i++) {
        for (ll j = 0; j < vert.size(); j++) {
            if (sijeku(hori[i], vert[j])) {
                dinic.ae(i+1, j+1 + hori.size(), 1);
            }
        }
    }

    for (ll v = 1; v <= hori.size(); v++) dinic.ae(0, v, 1);
    for (ll v = hori.size()+1; v <= n; v++) dinic.ae(v, MAXN-1, 1);

    cout << n - dinic.max_flow() << '\n';
}

int main() {
    // freopen("steeple.in", "r", stdin);
    // freopen("steeple.out", "w", stdout);
 
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    solve();
}
