#include <iostream>
#include <vector>
#define int long long
using namespace std;
using PII=pair<int, int>;

const int N=100013, L=128;
int n, m;
vector<PII> s[N];
int dp[N][L], sum[L]={0}, ans[7]={0};

void dfs(int u, int p)
{
    for (auto [v, w]:s[u]) if (v!=p) dfs(v, u);
    
    dp[u][0]=1;
    for (auto [v, w]:s[u]) if (v!=p)
    {
        for (int i=0; i<L; i++) if (dp[u][i])
        {
            for (int j=0; j<L; j++) if (dp[v][j])
            {
                sum[i|j|(1<<w)]+=dp[u][i]*dp[v][j];
            }
        }
        for (int i=0; i<L; i++) dp[u][i|(1<<w)]+=dp[v][i];
    }
}

signed main()
{
    cin>>n;
    for (int i=0; i<n-1; i++)
    {
        int u, v, w; cin>>u>>v>>w; u--; v--; w--;
        s[u].push_back({v, w});
        s[v].push_back({u, w});
    }
    
    dfs(0, 0);
    for (int i=0; i<L; i++)
    {
        int cor=0;
        for (int j=0; j<7; j++) if ((i>>j)&1) cor++;
        ans[cor]+=sum[i];
    }
    for (int i=1; i<=7; i++) cout<<ans[i]*2<<' '; cout<<endl;
    return 0;
}