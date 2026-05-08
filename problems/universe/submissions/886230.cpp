#include <bits/stdc++.h>
#define int long long
using namespace std;
vector<int> g[100005];
int a[100005];
int ans = 0;
int n, k;
void dfs(int u, int p, int st)
{
    if(a[u] == 1)
    {
        st++;
    }
    else
    {
        st = 0;
    }
    if(st > k)
    {
        return;
    }
    bool leaf = true;
    for(int v : g[u])
    {
        if(v != p)
        {
            leaf = false;
            dfs(v, u, st);
        }
    }
    if(leaf)
    {
        ans++;
    }
}
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    for(int i = 0; i < n-1; i++)
    {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    dfs(1, -1, 0);
    cout << ans;
}
