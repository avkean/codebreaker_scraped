#include <iostream>
#include <queue>
#include <cassert>
using namespace std;

const int MN=2e5+13;
const int inf32=1e9;
int N, M, K;
char S[MN];
int dp[MN][6];

bool check(int mid)
{
    //cerr<<"CHECKING "<<mid<<endl;
    for (int i=0; i<=N; i++) for (int j=0; j<=K; j++) dp[i][j]=inf32;
    dp[0][0]=0;
    deque<int> q;
    for (int i=1; i<=N; i++)
    {
        if (S[i]=='0') q.push_back(i);
        while (q.size()>=2 && q[1]<=i-mid) q.pop_front();
        dp[i][0]=0;
        for (int j=1; j<=K; j++)
        {
            dp[i][j]=dp[i-1][j];
            if (q.size() && q[0]<=i-mid) dp[i][j]=min(dp[i][j], int(dp[q[0]-1][j-1]+q.size()-1));
            else if (i>=mid && j==1) dp[i][j]=min(dp[i][j], int(q.size()));
            //cerr<<i<<' '<<j<<": "<<dp[i][j]<<endl;
        }
    }
    return dp[N][K]<=M;
}

void driver()
{
    cin>>N>>M>>K;
    for (int i=1; i<=N; i++) cin>>S[i];
    int l=0, r=N+1;
    while (l+1<r)
    {
        int mid=(l+r)>>1;
        if (check(mid)) l=mid;
        else r=mid;
    }
    if (!l) cout<<-1<<endl;
    else cout<<l<<endl;
}

int main()
{
    int T; cin>>T;
    while (T--) driver();
    return 0;
}