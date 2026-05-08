#include <iostream>
using namespace std;
using ll=long long;

const int N=1013, M=10013;
int n;
ll e, l, x;
ll t[N], c[N], sum=0;
ll dp[M];

int main()
{
    cin>>n>>e>>l>>x; // 2 12 0 4
    for (int i=0; i<n; i++)
	{
		cin>>t[i]; // 3 4
		sum+=t[i]; // 7
	}
    for (int i=0; i<n; i++) cin>>c[i]; // 4 2
    
    for (int j=0; j<=sum; j++)
    {
        if (j<=t[0] && c[0]*j<=e) dp[j]=e-c[0]*j;
        else dp[j]=-1e18;
    }
    for (int i=1; i<n; i++)
    {
        for (int j=sum; j>=0; j--)
        {
            for (int k=0; k<=min((ll)j, t[i]); k++)
            {
                if (dp[j-k]<0) continue;
                dp[j]=max(dp[j], min(dp[j-k]+x, e+l*(j-k))-c[i]*k);
            }
        }
    }
    //for (int i=0; i<n; i++) for (int j=0; j<=sum; j++) cerr<<i<<' '<<j<<": "<<dp[i][j]<<endl;
    //cerr<<dp[n-1][6]<<endl;
    for (int j=sum; j>=0; j--) //if (dp[n-1][j]!=-1)
    {
        if (dp[j]>=0)
        {
            cout<<j<<endl;
            return 0;
        }
    }
}