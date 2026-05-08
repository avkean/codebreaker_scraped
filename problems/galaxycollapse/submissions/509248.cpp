#include <iostream>
#include <queue>
#include <tuple>
#include <vector>
#define fir first
#define sec second
using namespace std;
using PII=pair<int, int>;
using TIII=tuple<int, int, int>;

const int N=3013;
int n, m;
int t[N];
vector<PII> g[N][N];
bool vis[N][N]={0};

void bfs()
{
    queue<PII> q;
    for (int j=0; j<t[0]; j++)
    {
        q.push({0, j});
        vis[0][j]=1;
    }
    while (q.size())
    {
        auto [u, t]=q.front(); q.pop();
        //cerr<<u<<' '<<t<<endl;
        for (auto [v, s]:g[u][t]) if (!vis[v][s])
        {
            q.push({v, s});
            vis[v][s]=1;
        }
    }
}

int main()
{
    cin>>n>>m;
    for (int i=0; i<n; i++)
    {
        cin>>t[i];
        for (int j=0; j+1<t[i]; j++) g[i][j+1].push_back({i, j});
    }
    while (m--)
    {
        int u, v, w; cin>>u>>v>>w;
        for (int j=0; j<t[v] && j+w<t[u]; j++) g[u][j+w].push_back({v, j});
        for (int j=0; j<t[u] && j+w<t[v]; j++) g[v][j+w].push_back({u, j});
    }
    bfs();
    cin>>m;
    while (m--)
    {
        int u; cin>>u;
        bool flag=0;
        for (int j=t[u]-1; j>=0; j--) if (vis[u][j])
        {
            cout<<j<<endl;
            flag=1;
            break;
        }
        if (!flag) cout<<-1<<endl;
    }
    return 0;
}