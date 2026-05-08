#include <iostream>
#include <vector>
#include <queue>
#define se second
using namespace std;
using pii=pair<int, int>;

const int MN=3013;
int N, E, Q, D[MN];
vector<pii> G[MN];
bool vis[MN];
int dp[MN];

void dijk()
{
    for (int i=1; i<=N; i++) dp[i]=-1;
    priority_queue<pii> q;
    dp[1]=D[1]-1;
    q.push({dp[1], 1});
    while (q.size())
    {
        int u=q.top().se; q.pop();
        //cerr<<u<<": "<<dp[u]<<endl;
        if (vis[u]) continue;
        vis[u]=1;
        for (auto [v, w]:G[u])
        {
            if (dp[v]<min(dp[u]-w, D[v]-1))
            {
                dp[v]=min(dp[u]-w, D[v]-1);
                q.push({dp[v], v});
            }
        }
    }
}

int main()
{
    cin>>N>>E;
    for (int i=1; i<=N; i++) cin>>D[i];
    while (E--)
    {
        int U, V, W; cin>>U>>V>>W;
        U++; V++;
        G[U].push_back({V, W});
        G[V].push_back({U, W});
    }
    dijk();
    cin>>Q;
    while (Q--)
    {
        int U; cin>>U;
        U++;
        cout<<dp[U]<<endl;
    }
    return 0;
}