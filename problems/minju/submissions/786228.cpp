#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n, z, b;
vector <vector <ll>> adj;
vector <bool> check;
vector <ll> dis;
ll entry (ll a, ll p) {
    check[a] = 1;
    for (auto i : adj[a]) {
        if (i == p) continue;
        if (check[i] == 0) {
            ll temp = entry(i, a);
            if (temp >= 0) {
                return temp;
            }
            continue;
        }
        if (check[i] == 1) {
            return i;
        }
    }
    return -1;
}
void bfs (ll origin) {
    dis.clear();
    dis.resize(n, -1);
    queue <ll> que;
    que.push(origin);
    dis[origin] = 0;
    while (!que.empty()) {
        ll a = que.front();
        que.pop();
        for (auto i : adj[a]) {
            if (dis[i] == -1) {
                dis[i] = dis[a] + 1;
                que.push(i);
            }
        }
    }
    return;
}
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> z >> b;
    z--;b--;
    adj.resize(n);
    check.resize(n, 0);
    for (ll i = 0; i < n; i++) {
        ll temp, t;
        cin >> temp >> t;
        temp--;t--;
        adj[temp].push_back(t);
        adj[t].push_back(temp);
    }
    ll origin_b = entry(b, -1);
    bfs(origin_b);
    ll zane = dis[b];
    ll minju = dis[z];
    if (minju > zane) {
        cout << "YES" << endl;
    }
    else {
        cout << "NO" << endl;
    }
    return 0;
}
