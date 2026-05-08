#include <iostream>
using namespace std;

const int MN=1e6+13;
const int inf32=1e9;
int N, K, L, pre[MN];
int mn[MN];

int main()
{
    cin>>N>>K>>L; L=((L+K-1)/K)*K;
    for (int i=1; i<=N; i++)
    {
        int A; cin>>A;
        pre[i]=pre[i-1]+A;
    }
    for (int i=0; i<K; i++) mn[i]=inf32;
    int ans=-inf32;
    for (int i=0; i<=N; i++)
    {
        if (i>=L) mn[i%K]=min(mn[i%K], pre[i-L]);
        ans=max(ans, pre[i]-mn[i%K]);
    }
    if (!L) ans=max(ans, 0);
    cout<<ans<<endl;
    return 0;
}