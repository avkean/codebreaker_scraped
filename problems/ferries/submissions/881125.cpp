#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll n, m; cin >> n >> m;
    vector<priority_queue<ll>> cost(n); vector<vector<ll>> rev(n);
    while (m --> 0) {
        ll a, b, c; cin >> a >> b >> c; a--; b--;
        cost[a].emplace(c);
        rev[b].emplace_back(a);
    }

    vector<ll> d(n, LLONG_MAX);
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<pair<ll, ll>>> q;

    d[n - 1] = 0;
    q.emplace(0, n - 1);

    while (!q.empty()) {
        auto [c, v] = q.top(); q.pop();
        if (c != d[v]) continue;
        for (ll u : rev[v]) {
            if (d[u] > c + cost[u].top()) {
                d[u] = c + cost[u].top();
                q.emplace(d[u], u);
            }
            cost[u].pop();
        }
    }

    cout << d[0];
}
