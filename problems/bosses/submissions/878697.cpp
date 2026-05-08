#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n;
vector <vector <ll>> adj;
vector <vector <ll>> tree;
vector <bool> check;
queue <ll> que;
ll l;
ll dfs (ll a, ll p) {
    ll temp = 0;
    for (auto i : tree[a]) {
        if (i != p) {
            temp += dfs(i, a);
        }
    }
    temp++;
    l += temp;
    return temp;
}

ll bfs (ll root) {
    que.push(root);
    check[root] = 1;
    ll ct = 1;
    while (!que.empty()) {
        ll a = que.front();
        que.pop();
        for (auto i : adj[a]) {
            if (check[i] == 0) {
                check[i] = 1;
                ct++;
                que.push(i);
                tree[a].push_back(i);
            }
        }
    }
    return ct;
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n;
    adj.resize(n);
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        for (ll j = 0; j < a; j++) {
            ll b;
            cin >> b;
            b--;
            adj[b].push_back(i);
        }
    }
    ll res = LLONG_MAX;
    for (ll i = 0; i < n; i++) {
        //cout << "root: " << i << endl;
        tree.clear();
        tree.resize(n);
        check.clear();
        check.resize(n, 0);
        ll a = bfs(i);
        if (a < n) continue;
        l = 0;
        dfs(i, i);
        res = min(res, l);
    }
    cout << res << "\n";
    return 0;
}
