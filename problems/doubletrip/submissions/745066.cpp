#include <bits/stdc++.h>
using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
int n, e, a, b, c;
const int maxn = 2e5 + 5;

vector<int> g[maxn];
ll p[maxn], s[maxn];

void Input()
{
    cin >> n >> e >> a >> b >> c;
    for (int i = 1; i <= e; i++) cin >> p[i];
    sort(p + 1, p + e + 1);
    for (int i = 1; i <= e; i++) s[i] = s[i - 1] + p[i];

    for (int i = 1; i <= e; i++)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
}

int da[maxn], db[maxn], dc[maxn];

void BFS(int start, int dist[])
{
    for (int i = 1; i <= n; i++) dist[i] = -1;
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int v : g[u])
        {
            if (dist[v] == -1)
            {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}

void Bai()
{
    BFS(a, da);
    BFS(b, db);
    BFS(c, dc);

    ll ans = LLONG_MAX;
    for (int i = 1; i <= n; i++)
    {
        ll x = db[i];
        ll y = da[i] + dc[i];
        if (x + y > e) continue; // cannot use more edges than exist
        ll cost = s[x] + s[x + y];
        ans = min(ans, cost);
    }
    cout << ans << "\n";
}

int main()
{
    Init();
    Input();
    Bai();
    return 0;
}
