// https://codebreaker.xyz/problem/flip
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, l;
    cin >> n >> m >> l;
    vector<vector<tuple<int, int, int>>> node(n); // {v, w, cost}
    for (int i = 0; i < m; i++)
    {
        int a, b, c;
        cin >> a >> b >> c;
        a--;
        b--;
        node[a].emplace_back(b, c, 0);
        node[b].emplace_back(a, c, 1);
    }
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq; // dist, to, f
    vector<vector<int>> dist(n, vector<int>(m + 1, LLONG_MAX));                                           // {to : flips} -> dist
    dist[0][0] = 0;
    pq.push({0, 0, 0});
    while (!pq.empty())
    {
        auto [d, t, f] = pq.top();
        pq.pop();
        if (d != dist[t][f])
        {
            continue;
        }
        for (auto [v, w, cost] : node[t])
        {
            int cost_f = f + cost;
            if (cost_f > m)
            {
                continue;
            }
            int re_w = w + d;
            if (re_w < dist[v][cost_f])
            {
                dist[v][cost_f] = re_w;
                pq.push({re_w, v, cost_f});
            }
        }
    }
    int ans = -1;
    for (int i = 0; i <= m; i++)
    {
        if (dist[n - 1][i] <= l)
        {
            ans = i;
            break;
        }
    }
    cout << ans;
}