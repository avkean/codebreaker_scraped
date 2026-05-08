#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n;
vector <vector <pair <ll, ll>>> vec;
ll dijkstra (ll mid) {
    priority_queue <pair <ll, ll>, vector <pair <ll, ll>>, greater <pair <ll, ll>>> que;
    vector <ll> ct(n, INT_MAX);
    que.push({0, 0});
    ct[0] = 0;
    while (!que.empty()) {
        const ll a = que.top().first, b = que.top().second;
        que.pop();
        if (a != ct[b]) continue;
        for (auto i : vec[b]) {
            ll f = i.first, s = i.second;
            if (a + (f >= mid) < ct[s]) {
                ct[s] = a + (f >= mid);
                que.push({ct[s], s});
            }
        }
    }
    return ct[n - 1] - 1;
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll e, k;
    cin >> n >> e >> k;
    vec.resize(n);
    vector <ll> weight;
    for (ll i = 0; i < e; i++) {
        ll a, b, c;
        cin >> a >> b >> c;
        weight.push_back(c);
        a--;b--;
        vec[a].push_back({c, b});
        vec[b].push_back({c, a});
    }
    sort(weight.begin(), weight.end());
    ll l = 0, r = weight.size() - 1, res = -1;
    while (l <= r) {
        ll mid = (l + r) / 2;
        ll temp = dijkstra(weight[mid]);
        if (temp < k - 1) {
            r = mid - 1;
        }
        else {
            l = mid + 1;
            res = weight[mid];
        }
    }
    cout << res << endl;
    return 0;
}

