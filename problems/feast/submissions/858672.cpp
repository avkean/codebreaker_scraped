#include <iostream>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pli=pair<ll, int>;

const int MN=3e5+13;
int N, K;
ll A[MN];
pli dp[MN][2];

pli alien(ll lambda)
{
    //cerr<<"AT "<<lambda<<endl;
    dp[1][0]={0, 0}; dp[1][1]={A[1]-lambda, 1};
    for (int i=2; i<=N; i++)
    {
        dp[i][0]=max(dp[i-1][0], dp[i-1][1]);
        dp[i][1]={dp[i-1][0].fi+A[i]-lambda, dp[i-1][0].se+1};
        dp[i][1]=max(dp[i][1], {dp[i-1][1].fi+A[i], dp[i-1][1].se});
        //cerr<<i<<" 0"<<": "<<dp[i][0].fi<<' '<<dp[i][0].se<<endl;
        //cerr<<i<<" 1"<<": "<<dp[i][1].fi<<' '<<dp[i][1].se<<endl;
    }
    return max(dp[N][0], dp[N][1]);
}

int main()
{
    cin>>N>>K;
    for (int i=1; i<=N; i++) cin>>A[i];
    ll l=0, r=1e18;
    while (l+1<r)
    {
        ll mid=(l+r)>>1;
        if (alien(mid).se>=K) l=mid;
        else r=mid;
    }
    cout<<alien(l).fi+l*K<<endl;
    return 0;
}